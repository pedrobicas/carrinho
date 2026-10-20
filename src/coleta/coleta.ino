/*
 * CP2 - Coleta REAL HC-SR04 com o ESP32 (L298N desligado).
 * Conectar TRIG GPIO18 e ECHO GPIO19 (via divisor 5V -> 3.3V).
 * Formato da serial: timestamp,dist_cm, 10Hz, 115200 baud.
 * Mesmo filtro utilizado na inferencia: clamp em 200, invalido <2 repete,
 * mediana das 3 leituras. Nao gera dados artificiais.
 */
#include <Arduino.h>
constexpr int TRIG_PIN = 18;
constexpr int ECHO_PIN = 19;
constexpr uint32_t PERIODO_MS = 100;
uint32_t proximaAmostraMs = 0;
float ultimaValida = 200.0f;
float historico[3] = {200,200,200};

float lerDistanciaTratada() {
  digitalWrite(TRIG_PIN, LOW);delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duracao = pulseIn(ECHO_PIN,HIGH,25000UL);
  float d = duracao == 0 ? 200.0f : (duracao * 0.0343f) / 2.0f;
  if (d>=200.0f) d = 200.0f;
  else if (d<2.0f) d = ultimaValida;
  ultimaValida=d;
  historico[0]=historico[1];historico[1]=historico[2];historico[2]=d;
  const float a=historico[0], b=historico[1], c=historico[2];
  return ((a>b) ? ((b>c)?b:((a>c)?c:a)) : ((a>c)?a:((b>c)?c:b)));
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN,OUTPUT);pinMode(ECHO_PIN,INPUT);
  digitalWrite(TRIG_PIN,LOW);
  proximaAmostraMs=millis()+100;
  Serial.println("timestamp,dist_cm");
}

void loop() {
  if ((int32_t)(millis()-proximaAmostraMs)<0) return;
  uint32_t agora=millis();
  // preserva marca temporal real, sem substituir ausencias por medidas inventadas
  float d=lerDistanciaTratada();
  Serial.print(agora);Serial.print(',');Serial.println(d,2);
  proximaAmostraMs=agora+PERIODO_MS;
}
