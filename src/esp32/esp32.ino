/*
 * FIAP Maker Lab - CP2 TinyML | ESP32 classico + L298N + HC-SR04
 * Firmware principal do repositorio: Wi-Fi do CP1 + inferencia TinyML do CP2.
 * Requer biblioteca Arduino exportada do projeto Edge Impulse do grupo.
 * Substitua o #include pelo cabecalho efetivamente gerado pela sua biblioteca,
 * mantendo 1 eixo dist_cm, 10Hz, 20 valores e mesmas classes.
 * Nao usar em via publica. Testar com rodas levantadas inicialmente.
 */
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <cstring>
// TODO (apos treinamento): instale a biblioteca do grupo e ajuste este include.
// Sem a biblioteca real, a inferencia TinyML nao compila/executa.
#include <carrinho_tinyml_inferencing.h>

// WIFI: edite para usar o hotspot do celular; deixado vazio inicia um Access Point.
const char* WIFI_SSID = "";
const char* WIFI_PASSWORD = "";
const char* AP_NAME = "Carrinho-CP2";
const char* AP_PASSWORD = "trocar123"; // Mude antes de conectar outras pessoas

// Pinagem do firmware CP1 funcional do proprio repositorio (ESP32 classico / L298N)
constexpr int IN1 = 27, IN2 = 26, ENA = 14;
constexpr int IN3 = 33, IN4 = 25, ENB = 32;
// Pinos sugeridos anteriormente para o HC-SR04. Confirmar instalacao fisica.
constexpr int TRIG_PIN = 18, ECHO_PIN = 19;
// O ECHO do HC-SR04 e 5V: usar divisor resistivo para entregar 3,3V ao ESP32.

constexpr int PWM_FREQ_HZ = 5000;
constexpr int PWM_BITS = 8;
constexpr int PWM_MIN_PARTIDA = 160;
constexpr uint32_t AMOSTRAGEM_MS = 100;  // 10 Hz
constexpr uint32_t INFERENCIA_MS = 500;  // atualiza a cada 0,5s
constexpr uint32_t COMANDO_EXPIRA_MS = 800;
constexpr float CONFIANCA_MINIMA = 0.60f;
constexpr float PARADA_EMERGENCIA_CM = 8.0f; // protecao independente do TinyML
constexpr uint8_t VELOCIDADE_AUTONOMA = 68;
constexpr uint8_t VELOCIDADE_APROXIMANDO = 34;

#if EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE != 20
#error "Modelo incompativel: esperado 20 valores por janela; ajuste o Impulse ou o firmware."
#endif
#if EI_CLASSIFIER_INTERVAL_MS != 100
#error "Modelo incompativel: esperado um valor a cada 100ms (10Hz)."
#endif
#if EI_CLASSIFIER_LABEL_COUNT != 3
#error "Modelo incompativel: esperado 3 classes."
#endif

WebServer server(80);
enum Mode { MANUAL, TINYML };
Mode modo = MANUAL;
String ultimaAcao = "parado";
String classeAtual = "aguardando";
float confiancaAtual = 0.0f;
float distanciaAtual = 200.0f;
bool perigoAtual = false;
uint8_t velocidadeManual = 70;
uint32_t ultimaAmostraMs = 0;
uint32_t ultimaInferenciaMs = 0;
uint32_t ultimoComandoMs = 0;
uint32_t duracaoInferenciaMs = 0;
uint32_t ultimoStatusSerialMs = 0;
float janela[EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE] = {};
size_t amostrasJanela = 0;

// Filtro igual ao usado nos dados de referencia: sem eco/ >=200=>200,
// leitura <2cm=>ultima valida, mediana de tres leituras.
float lerDistanciaTratada() {
  static float ultimaValida = 200.0f;
  static float h[3] = {200.0f, 200.0f, 200.0f};
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  const unsigned long duracao = pulseIn(ECHO_PIN, HIGH, 25000UL);
  float d = duracao == 0 ? 200.0f : (duracao * 0.0343f) / 2.0f;
  if (d >= 200.0f) d = 200.0f;
  else if (d < 2.0f) d = ultimaValida;
  ultimaValida = d;
  h[0] = h[1]; h[1] = h[2]; h[2] = d;
  const float a = h[0], b = h[1], c = h[2];
  return ((a > b) ? ((b > c) ? b : ((a > c) ? c : a))
                  : ((a > c) ? a : ((b > c) ? c : b)));
}

void parar() {
  ledcWrite(ENA, 0);
  ledcWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  ultimaAcao = "parado";
}

uint8_t velocidadePWM(uint8_t percentual) {
  if (percentual == 0) return 0;
  return (uint8_t)map(percentual, 1, 100, PWM_MIN_PARTIDA, 255);
}

void mover(const String& direcao, uint8_t percentual) {
  if (percentual == 0 || direcao == "parado") { parar(); return; }
  // Configuracao de sentido preservada do src/esp32.ino original.
  if (direcao == "frente") {
    digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  } else if (direcao == "re") {
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  } else if (direcao == "esquerda") {
    digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  } else if (direcao == "direita") {
    digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  } else { parar(); return; }
  const uint8_t pwm = velocidadePWM(percentual);
  ledcWrite(ENA, pwm); ledcWrite(ENB, pwm);
  ultimaAcao = direcao;
}

void definirModo(Mode novo) {
  parar();
  modo = novo;
  amostrasJanela = 0;
  ultimaAmostraMs = millis();
  ultimaInferenciaMs = millis();
  ultimoComandoMs = millis();
  classeAtual = novo == TINYML ? "coletando janela" : "desligado";
  confiancaAtual = 0;
  perigoAtual = false;
  Serial.printf("[MODO] %s\n", novo == TINYML ? "tinyml" : "manual");
}

void comandoManual(const String& direcao) {
  if (modo != MANUAL) {
    server.send(409, "text/plain", "Desative TinyML para controlar manualmente.");
    return;
  }
  ultimoComandoMs = millis();
  if (direcao == "parado") parar();
  else mover(direcao, velocidadeManual);
  server.send(200, "text/plain", ultimaAcao);
}

const char PAGINA[] PROGMEM = R"HTML(
<!doctype html><html lang="pt-BR"><head><meta charset="utf-8" />
<meta name="viewport" content="width=device-width,initial-scale=1" />
<title>Carrinho · Maker Lab CP2</title><style>
:root{color-scheme:dark;font-family:system-ui,-apple-system,Segoe UI,sans-serif}
*{box-sizing:border-box}body{background:#090b11;color:#e8eaf0;margin:0;padding:24px}
main{max-width:670px;margin:auto}h1{font-size:clamp(26px,5vw,40px);letter-spacing:-.05em;margin:4px 0}
small,.muted{color:#98a0b2}.top{display:flex;gap:10px;justify-content:space-between;align-items:center}
.tag{color:#79c5a5;border:1px solid #3a6558;border-radius:30px;padding:7px 12px;font-size:12px}
section{background:#151a25;border:1px solid #30384b;border-radius:16px;padding:18px;margin-top:20px}
label{display:block;color:#a9b5ce;margin-bottom:8px}.cols{display:grid;grid-template-columns:repeat(3,1fr);gap:10px}
.cols strong{display:block;font-size:25px;margin-top:4px;word-break:break-word}.tabs{display:flex;gap:10px}
button{cursor:pointer;background:#242d3f;border:1px solid #39465d;color:#f2f5ff;padding:14px;border-radius:10px;font-weight:600;touch-action:none}
button.on{background:#3474ff;border-color:#3474ff;color:#fff}
button:active{transform:scale(.97)}.pad{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;max-width:390px;margin:14px auto}
.pad button{height:66px;font-size:18px}.pad .stop{background:#9f333b;border-color:#d55663}
input{width:100%;accent-color:#6a9bff}.foot{font-size:12px;color:#9ca7bb;margin-top:18px}
@media(max-width:420px){.cols strong{font-size:19px}.top{align-items:flex-start}}
</style></head><body><main><div class="top"><small>FIAP / MAKER LAB / CP02</small><span class="tag">ESP32 · TinyML</span></div>
<h1>Carrinho-Robô</h1><p class="muted">Controle manual e inferência local com Edge Impulse.</p>
<section><div class="tabs"><button id="manual" class="on" onclick="mode('manual')">Manual</button>
<button id="tinyml" onclick="mode('tinyml')">TinyML automático</button></div>
<p class="muted" id="modeHint">Segure um botão para mover. Ao soltar, o carrinho para.</p></section>
<section><div class="cols"><div><label>Distância</label><strong id="dist">--</strong></div>
<div><label>Classe do modelo</label><strong id="label">--</strong></div>
<div><label>Confiança</label><strong id="confidence">--</strong></div></div>
<p class="muted" id="action">Ação: parado</p></section>
<section id="controls"><label>Controle do movimento</label><div class="pad">
<div></div><button data-dir="frente">↑</button><div></div>
<button data-dir="esquerda">←</button><button class="stop" onclick="stop()">PARAR</button><button data-dir="direita">→</button>
<div></div><button data-dir="re">↓</button><div></div></div>
<label for="speed">Velocidade manual: <span id="speedValue">70</span>%</label>
<input id="speed" type="range" min="0" max="100" value="70" oninput="speed(this.value)" />
</section><p class="foot">Segurança: mantenha as rodas suspensas no primeiro teste. Parada de emergência abaixo de 8 cm.</p></main>
<script>
let hold=null;let tiny=false;
async function req(path){try{await fetch(path,{cache:'no-store'})}catch(e){console.warn(e)}}
async function stop(){if(hold){clearInterval(hold);hold=null}await req('/stop')}
async function mode(v){await stop();await req('/api/mode?value='+v);tiny=(v==='tinyml');await refresh()}
function speed(v){document.getElementById('speedValue').textContent=v;req('/speed?value='+v)}
for(const b of document.querySelectorAll('[data-dir]')){
const dir=b.dataset.dir;
const end=()=>{if(!tiny)stop()};
b.addEventListener('pointerdown',e=>{if(tiny)return;e.preventDefault();b.setPointerCapture(e.pointerId);req('/'+({frente:'forward',re:'reverse',esquerda:'left',direita:'right'}[dir]));hold=setInterval(()=>req('/'+({frente:'forward',re:'reverse',esquerda:'left',direita:'right'}[dir])),250)});
b.addEventListener('pointerup',end);b.addEventListener('pointercancel',end);b.addEventListener('lostpointercapture',end)
}
async function refresh(){try{let x=await (await fetch('/api/status',{cache:'no-store'})).json();tiny=x.mode==='tinyml';
document.getElementById('dist').textContent=x.distance_cm.toFixed(1)+' cm';
document.getElementById('label').textContent=x.classification;
document.getElementById('confidence').textContent=Math.round(x.confidence*100)+'%';
document.getElementById('action').textContent='Ação: '+x.action+(x.emergency?' · FREIO DE EMERGÊNCIA':'')+' · '+x.samples+'/20 amostras';
document.getElementById('manual').classList.toggle('on',!tiny);document.getElementById('tinyml').classList.toggle('on',tiny);
document.getElementById('controls').style.opacity=tiny?'.4':'1';
document.getElementById('modeHint').textContent=tiny?'Modelo embarcado: classificação controla a velocidade e a parada.':'Segure um botão para mover. Ao soltar, o carrinho para.'
}catch(e){document.getElementById('action').textContent='Sem conexão com ESP32'}}
setInterval(refresh,500);refresh();window.addEventListener('blur',()=>{if(!tiny)stop()});
</script></body></html>
)HTML";

void enviarStatus() {
  String json = "{\"mode\":\"";
  json += modo == TINYML ? "tinyml" : "manual";
  json += "\",\"action\":\"" + ultimaAcao + "\",\"classification\":\"" + classeAtual;
  json += "\",\"distance_cm\":" + String(distanciaAtual, 2);
  json += ",\"confidence\":" + String(confiancaAtual, 4);
  json += ",\"samples\":" + String(amostrasJanela);
  json += ",\"emergency\":"; json += perigoAtual ? "true" : "false";
  json += ",\"inference_ms\":" + String(duracaoInferenciaMs) + "}";
  server.send(200, "application/json; charset=utf-8", json);
}

void configurarServidor() {
  server.on("/", [](){server.send_P(200, "text/html; charset=utf-8", PAGINA);});
  server.on("/api/status", enviarStatus);
  server.on("/api/mode", [](){
    String val = server.arg("value");
    if (val == "manual") definirModo(MANUAL);
    else if (val == "tinyml") definirModo(TINYML);
    else {server.send(400,"text/plain","Modo invalido");return;}
    server.send(200, "text/plain", val);
  });
  server.on("/forward", [](){comandoManual("frente");});
  server.on("/reverse", [](){comandoManual("re");});
  server.on("/left", [](){comandoManual("esquerda");});
  server.on("/right", [](){comandoManual("direita");});
  server.on("/stop", [](){
    // Botao de parada tem prioridade e DESATIVA o modo autonomo.
    if (modo == TINYML) definirModo(MANUAL);
    else parar();
    server.send(200,"text/plain","Parado");
  });
  server.on("/speed", [](){
    if (!server.hasArg("value")) {server.send(400,"text/plain","Falta value");return;}
    velocidadeManual = constrain(server.arg("value").toInt(), 0, 100);
    if (modo == MANUAL && ultimaAcao != "parado") mover(ultimaAcao, velocidadeManual);
    server.send(200,"text/plain",String(velocidadeManual));
  });
  server.begin();
}

void coletarAmostra() {
  const uint32_t agora = millis();
  if (agora - ultimaAmostraMs < AMOSTRAGEM_MS) return;
  if (agora - ultimaAmostraMs > 4 * AMOSTRAGEM_MS && modo == TINYML) {
    // Janelas com buracos no tempo nao podem ser usadas na inferencia.
    amostrasJanela = 0;
    parar();
    classeAtual = "reconstruindo janela";
  }
  ultimaAmostraMs = agora;
  distanciaAtual = lerDistanciaTratada();
  perigoAtual = distanciaAtual <= PARADA_EMERGENCIA_CM;
  if (modo != TINYML) return;
  if (amostrasJanela < EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE) {
    janela[amostrasJanela++] = distanciaAtual;
  } else {
    memmove(janela, janela + 1, sizeof(float) * (EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE - 1));
    janela[EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE - 1] = distanciaAtual;
  }
  if (perigoAtual) {parar();classeAtual = "freio de emergencia";}
}

void inferirEAgir() {
  if (modo != TINYML || amostrasJanela != EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE) return;
  uint32_t agora = millis();
  if (agora - ultimaInferenciaMs < INFERENCIA_MS) return;
  ultimaInferenciaMs = agora;

  signal_t sinal;
  if (numpy::signal_from_buffer(janela, EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE, &sinal) != 0) {
    parar();classeAtual = "erro de sinal";return;
  }
  ei_impulse_result_t resultado = {0};
  uint32_t inicio = millis();
  EI_IMPULSE_ERROR erro = run_classifier(&sinal, &resultado, false);
  duracaoInferenciaMs = millis() - inicio;
  if (erro != EI_IMPULSE_OK) {parar();classeAtual = "erro de inferencia";return;}

  int vencedor = 0;
  for (int i = 1; i < EI_CLASSIFIER_LABEL_COUNT; i++)
    if (resultado.classification[i].value > resultado.classification[vencedor].value) vencedor = i;
  classeAtual = resultado.classification[vencedor].label;
  confiancaAtual = resultado.classification[vencedor].value;
  Serial.printf("[INFERENCIA] dist=%.1fcm | ", distanciaAtual);
  for (int i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
    Serial.print(resultado.classification[i].label);
    Serial.print("=");
    Serial.print(resultado.classification[i].value, 3);
    Serial.print(" | ");
  }
  Serial.printf("classe=%s | confianca=%.3f | %lums\n",
      classeAtual.c_str(), confiancaAtual, (unsigned long)duracaoInferenciaMs);

  if (perigoAtual) {
    parar(); Serial.println("[ACAO] freio de emergencia (<8cm)"); return;
  }
  if (confiancaAtual < CONFIANCA_MINIMA) {
    parar(); Serial.println("[ACAO] sem confianca suficiente -> parado"); return;
  }
  if (classeAtual == "obstaculo") parar();
  else if (classeAtual == "aproximando") mover("frente", VELOCIDADE_APROXIMANDO);
  else if (classeAtual == "livre") mover("frente", VELOCIDADE_AUTONOMA);
  else parar();
  Serial.print("[ACAO] "); Serial.println(ultimaAcao);
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1,OUTPUT);pinMode(IN2,OUTPUT);pinMode(IN3,OUTPUT);pinMode(IN4,OUTPUT);
  pinMode(TRIG_PIN,OUTPUT);pinMode(ECHO_PIN,INPUT);
  digitalWrite(TRIG_PIN,LOW);
  ledcAttach(ENA,PWM_FREQ_HZ,PWM_BITS);
  ledcAttach(ENB,PWM_FREQ_HZ,PWM_BITS);
  parar();
  definirModo(MANUAL);
  if (strlen(WIFI_SSID)>0) {
    WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
    const uint32_t limite = millis() + 10000;
    while (WiFi.status()!=WL_CONNECTED && (int32_t)(limite-millis())>0) delay(100);
  }
  if (WiFi.status()!=WL_CONNECTED) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_NAME,AP_PASSWORD);
    Serial.print("[REDE] AP ");Serial.print(AP_NAME);Serial.print(" | IP ");Serial.println(WiFi.softAPIP());
  } else {
    Serial.print("[REDE] IP ");Serial.println(WiFi.localIP());
  }
  configurarServidor();
  Serial.println("[BOOT] Controle manual disponivel. TinyML desligado por padrao.");
}

void loop() {
  server.handleClient();
  coletarAmostra();
  inferirEAgir();
  if (modo == MANUAL && ultimaAcao != "parado" && millis() - ultimoComandoMs > COMANDO_EXPIRA_MS) parar();
  if (millis() - ultimoStatusSerialMs > 3000) {
    ultimoStatusSerialMs = millis();
    Serial.printf("[STATUS] %s | dist=%.1fcm | classe=%s | movimento=%s\n",
      modo==TINYML ? "tinyml":"manual",distanciaAtual,classeAtual.c_str(),ultimaAcao.c_str());
  }
}
