# Posição dos Componentes

```mermaid
flowchart TB
    subgraph TOP[Vista superior do carrinho]
      FRONT[Frente]
      ESP[ESP32-C3<br/>acessível pela USB-C]
      BAT[4x AA<br/>posição central]
      TB[TB6612FNG<br/>próximo aos motores]
      XL[XL6009<br/>próximo à bateria]
      LEFT((Motor E))
      RIGHT((Motor D))
      CAST((Roda universal))

      FRONT --> ESP --> BAT --> TB --> XL --> CAST
      LEFT --- TB
      TB --- RIGHT
    end
```

## Organização

- Fixação com parafusos, espaçadores, fita dupla-face apropriada ou abraçadeiras, conforme disponibilidade do laboratório.
- Fios de potência organizados pelas laterais do chassi.
- Jumpers de controle presos para evitar contato com as rodas.
- Porta USB-C do ESP32 voltada para uma lateral acessível.
