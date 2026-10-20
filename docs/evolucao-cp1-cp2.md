# Comparação dos ZIPs e decisões de integração

## Repositório original `carrinho-main.zip`

- Documentação de **proposta inicial** para ESP32-C3 Super Mini + TB6612FNG;
- firmware `src/esp32.ino` para **ESP32 clássico + L298N**, Wi-Fi e página HTML;
- GPIO de motores 27/26/14 e 33/25/32;
- sem leitura HC-SR04, CSV, Edge Impulse ou inferência;
- contém organizacão, requisitos, arquitetura, planilhas e vídeo da etapa anterior.

## ZIP de referência `Cp1-carrinho-makerlab-main.zip`

- Código `src/gedeane.ino` para ESP32 + L298N, 4WD, **Bluetooth Dabble**;
- hardware e funções extras: buzzer, OLED, autopiloto, além de HC-SR04 frontal (TRIG25/ECHO26);
- incorpora Edge Impulse por biblioteca `Brunin-project-1_inferencing` (modelo alheio) e usa 20 leituras/10Hz;
- 15 arquivos CSV, 605 leituras, 3 classes, 10 capturas do Studio e ZIP da biblioteca exportada;
- a própria documentação de referência cita **75% em Model testing** e **0% de F1 em `aproximando`**, frágil por ter poucos exemplos;
- README da referência tem **caminhos `firmware/` inconsistentes** com seu próprio ZIP (o sketch aparece em `src/gedeane.ino`).

## O que foi realmente feito aqui

- Mantida toda a documentação/organização do CP1 e seu firmware Wi-Fi, agora evoluído para `src/esp32/esp32.ino` com TinyML. A versão anterior é recuperável no histórico Git do CP1;
- adicionado código de coleta serial e programa Python para gerar CSVs **somente a partir de leituras reais**;
- criada a estrutura própria de dataset, evidências, modelo, resultados e demonstração;
- implementado no firmware novo: HC-SR04 + filtro, janela deslizante de 20 medições, classificação com `run_classifier()`, confiança mínima 60%, ações PWM/parar ligadas ao rótulo, freio de emergência e modo manual preservado via navegador;
- removidas dependências de Dabble, OLED e buzzer (não presentes no carrinho original);
- mantido e ampliado servidor Wi-Fi em modo AP como alternativa ao hotspot, com interface para habilitar/desabilitar TinyML, visualizar resultados e controlar manualmente;
- **não copiados** dados, prints ou modelo treinado do outro grupo para o GitHub final: só há instruções e atribuição de origem.

## Mudanças físicas indispensáveis

O carrinho original **não tinha sensor ultrassônico no sketch**. É necessário conectar HC-SR04 com TRIG GPIO18, ECHO GPIO19 (divisor de tensão), alimentação e terra. Se a montagem final foi feita com outra placa/pinagem, atualizar as constantes do sketch. A versão nova usa `ledcAttach`/`ledcWrite` das versões recentes do core ESP32 Arduino (3.x), iguais às do firmware existente.

## Limites honestos

Não é possível confirmar no ambiente desta entrega que o ESP32 foi conectado, que as bibliotecas comerciais estão licenciadas, que houve inferência física ou que o robô executou as ações. Os códigos são entregues para gravação e teste, e os passos práticos estão no README/Checklist.

## Organização final

O firmware atualizado está diretamente em `src/esp32/esp32.ino`, e o sketch de coleta em `src/coleta/coleta.ino`. Os demais artefatos ficam nas pastas de propósito específico na raiz. Não existe uma pasta de projeto CP2 paralela.
