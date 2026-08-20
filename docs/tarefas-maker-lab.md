# Entregáveis Maker Lab

## Tarefa 13 — Requisitos projeto – carrinho-robô

### Ficha de requisitos

- **Tipo de veículo:** carrinho robótico 2WD.
- **Estrutura:** chassi acrílico transparente.
- **Quantidade de motores:** 2 motores DC 3–6 V com redução.
- **Placa controladora:** ESP32-C3 Super Mini.
- **Driver de motores:** TB6612FNG Ponte H dupla.
- **Alimentação:** 4 pilhas AA.
- **Regulação da eletrônica:** XL6009 Buck-Boost ajustado para 5,0 V.
- **Controle:** Wi-Fi por interface web acessível pelo celular.
- **Posição dos componentes:** bateria central, controlador na região superior, driver próximo aos motores e conversor próximo à bateria.
- **Carenagem:** estrutura inicialmente aberta; eventual cobertura superior poderá ser adicionada sem impedir manutenção.

### Croqui

Consultar [`../diagrams/croqui-chassi.md`](../diagrams/croqui-chassi.md).

## Tarefa 15 — Arquitetura eletrônica - carrinho-robô

### Mudanças na estrutura do chassi

A estrutura comercial será utilizada como base e receberá os pontos de fixação necessários para:

- ESP32-C3;
- TB6612FNG;
- XL6009;
- organização dos cabos.

Mudanças adicionais poderão ser registradas após a montagem física.

### Conexões eletrônicas

Consultar [`../diagrams/conexoes-eletronicas.md`](../diagrams/conexoes-eletronicas.md).

### Diagrama de alimentação

Consultar [`../diagrams/alimentacao.md`](../diagrams/alimentacao.md).

### Posição e organização dos componentes

Consultar [`../diagrams/posicao-componentes.md`](../diagrams/posicao-componentes.md).
