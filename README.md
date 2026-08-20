# Carrinho-Robô 2WD com ESP32-C3

Projeto acadêmico desenvolvido para a disciplina **Project-based Maker Lab** da FIAP.

O objetivo é construir um carrinho-robô 2WD controlado sem fio por um celular, utilizando um **ESP32-C3 Super Mini** com comunicação Wi-Fi, um **driver TB6612FNG** para acionamento dos motores e alimentação por **4 pilhas AA**, com conversão regulada para o ESP32 através de um **XL6009 Buck-Boost**.

## Integrantes

| Integrante | RM |
|---|---:|
| Bryan | RM551305 |
| Felipe | RM99405 |
| Gabriel | RM98630 |
| Lucas | RM98607 |
| Pedro | RM99534 |

## Objetivos do projeto

- Construir um carrinho robótico funcional com duas rodas motorizadas.
- Controlar o carrinho sem fio por Wi-Fi usando um celular.
- Utilizar o ESP32-C3 como placa controladora principal.
- Permitir movimentos de frente, ré, esquerda, direita e giro no próprio eixo.
- Permitir controle de velocidade dos motores por PWM.
- Organizar a alimentação e a distribuição elétrica de forma segura e documentada.
- Manter a arquitetura simples, econômica e modular para futuras expansões.

## Componentes principais

| Componente | Quantidade | Função |
|---|---:|---|
| Kit 2WD Chassi Acrílico Transparente | 1 | Estrutura mecânica do robô |
| Motor DC 3–6 V com redução | 2 | Tração |
| Rodas | 2 | Locomoção |
| Roda universal | 1 | Apoio do chassi |
| ESP32-C3 Super Mini | 1 | Controle, lógica e Wi-Fi |
| TB6612FNG | 1 | Ponte H dupla para os dois motores |
| XL6009 Buck-Boost | 1 | Regulagem da alimentação do ESP32 |
| Suporte para 4 pilhas AA | 1 | Fonte principal de energia |
| Pilhas AA | 4 | Alimentação |
| Jumpers fêmea-fêmea | 1 kit | Sinais entre ESP32 e driver |
| Fio flexível 0,50 mm² vermelho/preto | 1 m de cada | Alimentação e motores |

## Arquitetura geral

```mermaid
flowchart TD
    C[Celular] <-->|Wi-Fi| E[ESP32-C3 Super Mini]
    E -->|PWM e direção| D[TB6612FNG]
    D --> ME[Motor esquerdo]
    D --> MD[Motor direito]
    B[4 pilhas AA] --> D
    B --> X[XL6009 Buck-Boost]
    X -->|5 V regulados| E
```

## Controle de movimento

| Comando | Motor esquerdo | Motor direito |
|---|---|---|
| Frente | Frente | Frente |
| Ré | Ré | Ré |
| Esquerda | Ré/parado | Frente |
| Direita | Frente | Ré/parado |
| Giro no próprio eixo à esquerda | Ré | Frente |
| Giro no próprio eixo à direita | Frente | Ré |
| Parar | Parado | Parado |

## Alimentação

As quatro pilhas AA alimentam diretamente o estágio de potência dos motores através do TB6612FNG. A mesma alimentação também é enviada ao conversor XL6009, cuja saída deve ser ajustada para **5,0 V** antes de ser ligada ao ESP32-C3.

Todos os GNDs do sistema devem estar interligados.

> **Importante:** ajustar e conferir a saída do XL6009 com multímetro antes de conectar o ESP32.

## Organização do repositório

```text
.
├── README.md
├── docs/
│   ├── requisitos.md
│   ├── arquitetura-eletronica.md
│   ├── montagem.md
│   └── tarefas-maker-lab.md
└── diagrams/
    ├── croqui-chassi.md
    ├── conexoes-eletronicas.md
    ├── alimentacao.md
    └── posicao-componentes.md
```

## Entregas relacionadas

### Tarefa 13 — Requisitos projeto – carrinho-robô
- Ficha de requisitos
- Dimensões
- Quantidade de motores
- Placa controladora
- Posição dos componentes
- Carenagem/cobertura
- Croqui do chassi

### Tarefa 15 — Arquitetura eletrônica
- Mudanças na estrutura do chassi
- Diagrama das conexões eletrônicas
- Diagrama de alimentação
- Posição e organização física dos componentes

Mais detalhes estão na pasta [`docs`](./docs/).
