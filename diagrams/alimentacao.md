# Diagrama de Alimentação

```mermaid
flowchart TD
    BAT[4 pilhas AA] --> SW[Interruptor do suporte]
    SW --> VM[VM - TB6612FNG]
    VM --> M1[Motor esquerdo]
    VM --> M2[Motor direito]
    SW --> XL[XL6009 Buck-Boost]
    XL -->|5,0 V regulados| ESP[ESP32-C3]
    ESP -. GND comum .- VM
    XL -. GND comum .- VM
```

## Regras de montagem

- Não alimentar os motores pelo ESP32.
- Ajustar o XL6009 para 5,0 V antes de conectar o ESP32.
- Todos os GNDs devem compartilhar a mesma referência.
- Usar fio flexível para alimentação e motores.
- Usar jumpers para sinais de controle.
