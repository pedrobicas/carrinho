# Diagrama de Conexões Eletrônicas

```mermaid
flowchart LR
    PHONE[Celular] <-->|Wi-Fi| ESP[ESP32-C3]
    ESP -->|AIN1 / AIN2 / PWMA| TB[TB6612FNG]
    ESP -->|BIN1 / BIN2 / PWMB| TB
    ESP -->|STBY| TB
    TB -->|A01 / A02| ME[Motor esquerdo]
    TB -->|B01 / B02| MD[Motor direito]
```

> A pinagem GPIO definitiva será definida e documentada durante a montagem física.
