# Croqui do Chassi

Vista superior conceitual. As medidas finais devem ser atualizadas após a medição física do kit montado.

```mermaid
flowchart TB
    subgraph CHASSI[Chassi Acrílico 2WD - Vista Superior]
      F[Frente]
      ESP[ESP32-C3]
      BAT[Suporte 4x AA]
      DRV[TB6612FNG]
      REG[XL6009]
      ME((Motor E))
      MD((Motor D))
      RU((Roda universal))
      F --> ESP
      ESP --> BAT
      BAT --> DRV
      DRV --> REG
      ME --- BAT
      BAT --- MD
      REG --> RU
    end
```

## Observações

- O suporte das pilhas deve permanecer próximo ao centro para melhorar o equilíbrio.
- O TB6612FNG deve ficar relativamente próximo aos motores.
- O ESP32-C3 deve ficar acessível para programação por USB-C.
