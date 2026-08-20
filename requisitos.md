# Ficha de Requisitos — Carrinho-Robô

## 1. Visão geral

O projeto consiste em um carrinho-robô 2WD controlado sem fio por um celular. O ESP32-C3 será responsável pela comunicação Wi-Fi, interpretação dos comandos e controle dos motores por meio do driver TB6612FNG.

## 2. Requisitos funcionais

| ID | Requisito |
|---|---|
| RF01 | O carrinho deve ser controlado sem fio por um celular. |
| RF02 | O carrinho deve se deslocar para frente. |
| RF03 | O carrinho deve se deslocar em marcha ré. |
| RF04 | O carrinho deve realizar curvas para esquerda e direita. |
| RF05 | O carrinho deve poder girar no próprio eixo. |
| RF06 | O carrinho deve possuir comando de parada. |
| RF07 | O sistema deve permitir controle de velocidade por PWM. |
| RF08 | O ESP32-C3 deve operar como controlador principal do sistema. |

## 3. Requisitos não funcionais

| ID | Requisito |
|---|---|
| RNF01 | A solução deve possuir baixo custo. |
| RNF02 | A estrutura deve permitir manutenção simples. |
| RNF03 | A montagem deve manter cabos e componentes organizados. |
| RNF04 | A eletrônica deve ser modular para permitir sensores futuros. |
| RNF05 | A alimentação do ESP32 deve ser regulada. |

## 4. Requisitos mecânicos

- Tipo: 2WD.
- Estrutura: chassi acrílico transparente comercial.
- Quantidade de motores: 2 motores DC com caixa de redução.
- Rodas motorizadas: 2.
- Apoio: 1 roda universal.
- Dimensões finais: conforme dimensões reais do chassi após montagem e medição em laboratório.
- Carenagem: inicialmente aberta, com possibilidade de cobertura superior leve e removível em versão futura.

## 5. Placa controladora

**ESP32-C3 Super Mini RISC-V**.

Motivos da escolha:

- Wi-Fi integrado;
- tamanho reduzido;
- baixo custo;
- PWM para controle de motores;
- quantidade de GPIOs suficiente para a arquitetura proposta;
- programação via USB-C.

## 6. Posição dos componentes

A proposta inicial é:

- ESP32-C3: região central/superior do chassi;
- TB6612FNG: próximo aos motores, reduzindo o comprimento dos fios de potência;
- XL6009: próximo ao suporte de baterias;
- suporte de 4 pilhas AA: região central/inferior do chassi para melhor distribuição de massa;
- motores: laterais do chassi;
- roda universal: extremidade oposta ao eixo principal de tração.
