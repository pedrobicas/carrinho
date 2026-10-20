# Dataset do grupo — a coletar com ESP32 real

Este diretório **não contém arquivos medidos pelo grupo** no momento da geração deste pacote. Isso é deliberado: a rubrica exige dados obtidos fisicamente pelo sensor do carrinho. Os 15 arquivos CSV do ZIP de referência **não foram copiados**: não há confirmação de que foram medidos por este grupo.

## Como coletar

1. Ligue o HC-SR04 a GPIO18 (TRIG) e GPIO19 (ECHO via divisor 5 V→3,3 V), GND comum. Não ligue o Echo de 5 V diretamente no ESP32.
2. Faça upload de `../src/coleta/coleta.ino`. Abra o Monitor Serial em 115200 para confirmar leituras como `1500,42.50`; depois **feche o Monitor Serial**, porque o Python precisa usar a mesma porta COM.
3. No terminal do PC, a partir da raiz deste repositório, execute:

```powershell
py -m pip install -r scripts/requirements.txt
py scripts/coletar_serial.py --porta COM5 --classe livre --segundos 20
py scripts/coletar_serial.py --porta COM5 --classe obstaculo --segundos 20
py scripts/coletar_serial.py --porta COM5 --classe aproximando --segundos 20
py scripts/validar_dataset.py
```

Altere COM5 para sua porta. Execute **várias vezes cada classe**, mudando ângulo, distância e ambiente (recomendação inicial: no mínimo 5 CSVs de 20 segundos por classe; aumente se a confusão for alta). O programa cria `livre.001.csv`, `livre.002.csv` etc. sem sobrescrever os anteriores. Cria também `.metadata.json` com hora de aquisição e número de amostras. Não envie esses arquivos JSON no uploader — selecione apenas CSV.

| Classe | Como posicionar o objeto e o carrinho |
|---|---|
| `livre` | frente livre, sem obstáculo próximo (distâncias acima de 40 cm) |
| `obstaculo` | obstáculo estável a ~8–22 cm, variar superfícies/posições |
| `aproximando` | alguém ou objeto se aproxima do HC-SR04 ao longo de uma janela de 2s; repetir movimentos |

**Importante:** não inventar dados nem trocar o nome de um CSV para fabricar outra classe. Na fase de coleta, o objeto precisa de fato estar na situação indicada. O CSV representa as medidas reais do ESP32. Se o sensor estiver desconectado, o filtro pode produzir 200 cm e aparentar erroneamente `livre`: confirme a operação com um obstáculo real.

Formato: `timestamp,dist_cm`, tempo em milissegundos desde a primeira leitura do arquivo e leitura frontal em centímetros. Frequência nominal 10 Hz; cada CSV deve conter pelo menos 20 pontos. O coletor identifica lacunas na amostragem e o validador as reporta.

A validação sem erros é **somente estrutural**; a autenticidade e a qualidade das medições precisam ser confirmadas pelo grupo no hardware.
