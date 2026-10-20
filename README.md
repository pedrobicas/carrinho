# Carrinho-Robô 2WD — ESP32, Wi-Fi e TinyML

Projeto de **Project-based Maker Lab (FIAP)**. O carrinho controlado pelo navegador, desenvolvido no CP1, evolui no CP2 para identificar situações à frente com o sensor ultrassônico **HC-SR04** e um modelo de classificação do **Edge Impulse** executado localmente no ESP32.

> **Estado do projeto:** o firmware de controle e inferência, coletor de dados, validador e documentação foram implementados no repositório. Ainda é necessário ao grupo coletar **seus próprios dados físicos**, treinar/exportar **seu próprio modelo**, instalar a biblioteca, compilar/gravar no ESP32 e documentar os testes reais. Nenhum treino ou medição física foi presumido como realizado.

## Integrantes

| Integrante | RM |
|---|---:|
| Bryan | 551305 |
| Felipe | 99405 |
| Gabriel | 98630 |
| Lucas | 98607 |
| Pedro | 99534 |

## Funcionalidades

- Controle **Wi-Fi no navegador**: frente, ré, esquerda, direita, velocidade e parada.
- Modo **TinyML automático** independente do controle manual, habilitado pela interface.
- Aquisição do HC-SR04 a **10 Hz**, com distância tratada por mediana das últimas 3 medições.
- Inferência com uma janela de **20 amostras** (2 segundos), atualizada a cada 500 ms com `run_classifier()` da biblioteca Edge Impulse do grupo.
- Ações pelos resultados do modelo: `livre` → avançar; `aproximando` → reduzir velocidade; `obstaculo` → parar. Classes desconhecidas, erros ou confiança menor que 60% → parar.
- Parada extra de emergência por distância medida **≤ 8 cm** e timeout de comandos manuais.
- Scripts Python para adquirir CSVs reais e validar o formato para o Edge Impulse.

## Arquitetura da evolução

```mermaid
flowchart LR
  S[HC-SR04] --> D[ESP32: leituras a 10 Hz]
  D --> CSV[Dados CSV reais]
  CSV --> EI[Edge Impulse: treino e teste]
  EI --> LIB[Biblioteca Arduino do grupo]
  LIB --> ESP[ESP32: run_classifier]
  D --> ESP
  ESP --> C{Classe prevista}
  C -->|livre| F[Avançar]
  C -->|aproximando| L[Reduzir velocidade]
  C -->|obstaculo| P[Parar]
  F --> M[L298N e motores]
  L --> M
  P --> M
  W[Navegador Wi-Fi] <--> ESP
```

No **CP1**, o celular enviava comandos para o ESP32 e o controlador definia PWM e direção. No **CP2**, a mesma placa e os mesmos motores recebem uma nova entrada do HC-SR04: a predição do modelo embarcado governa a velocidade/parada no modo automático. O histórico original do CP1 deve ser mantido no GitHub; não substitua os commits existentes ao publicar esta atualização.

## Estrutura atual do repositório

```text
carrinho/
├── src/
│   ├── esp32/esp32.ino             # firmware PRINCIPAL (manual + TinyML)
│   └── coleta/coleta.ino           # firmware alternativo para coleta serial
├── dataset/
│   ├── README.md                   # protocolo de coleta
│   └── csv/                        # medições reais, ao serem coletadas
├── edge-impulse/
│   ├── GUIA.md                     # importação, treino, teste e exportação
│   ├── RESULTADOS.md               # resultados do grupo, a preencher
│   └── evidencias/                 # capturas reais do Studio/ESP32
├── modelo/                         # biblioteca exportada do grupo
├── scripts/                        # capturador e validador CSV
├── demonstracao/                   # vídeo do comportamento físico
├── docs/                           # requisitos, hardware, evolução e checklist
├── diagrams/                       # diagramas históricos do CP1
├── organizacao/                    # planejamento do projeto
├── hardware/                       # vídeo/materiais anteriores
└── README.md
```

**Sketch principal:** [`src/esp32/esp32.ino`](src/esp32/esp32.ino). O CP2 foi **incorporado** ao firmware oficial; não há um segundo projeto separado. [`src/coleta/coleta.ino`](src/coleta/coleta.ino) é um sketch temporário que substitui o principal na placa somente durante a coleta dos dados e não movimenta os motores.

## Hardware e conexões

O README inicial do CP1 descrevia uma proposta com **ESP32-C3 Super Mini e TB6612FNG**, mas o código real entregue em `src/esp32.ino` tinha pinos e PWM para **ESP32 clássico e L298N**. Por isso, o firmware atualizado **usa a pinagem do código efetivamente fornecido**, conforme tabela abaixo. Se o carrinho físico usa C3/TB6612, esta pinagem **não serve** e precisa ser adaptada antes de energizar.

| Componente / sinal | GPIO / conexão |
|---|---|
| L298N IN1 / IN2 | 27 / 26 |
| L298N IN3 / IN4 | 33 / 25 |
| L298N ENA / ENB | 14 / 32 (PWM; remover jumpers ENA/ENB) |
| HC-SR04 TRIG / ECHO | 18 / 19 (**ECHO por divisor de tensão**) |
| HC-SR04 VCC | 5 V conforme especificação do módulo |
| GND | comum entre ESP32, L298N, sensor e fonte |

O HC-SR04 costuma enviar um sinal de **5 V em ECHO**. **Não ligue diretamente ao GPIO de 3,3 V:** use divisor resistivo, por exemplo **1 kΩ série do ECHO até o GPIO e 2,2 kΩ entre GPIO e GND**, ou conversor de nível adequado. Não ligue o driver sem conferir polaridade e alimentação; teste primeiro com as rodas suspensas.

## 1. Coletar dados do carrinho

1. Grave [`src/coleta/coleta.ino`](src/coleta/coleta.ino) na placa e confira as leituras no Serial Monitor em **115200 baud**. Feche o monitor antes de executar Python.
2. No Windows, a partir da raiz do repositório:

```powershell
py -m pip install -r scripts/requirements.txt
py scripts/coletar_serial.py --porta COM5 --classe livre --segundos 20
py scripts/coletar_serial.py --porta COM5 --classe obstaculo --segundos 20
py scripts/coletar_serial.py --porta COM5 --classe aproximando --segundos 20
py scripts/validar_dataset.py
```

3. Repita a coleta em situações e posições variadas (sugestão inicial: **5 capturas independentes por classe**). Ajuste `COM5` à porta detectada. Os CSVs aparecerão em [`dataset/csv/`](dataset/csv/) com horário relativo e valores medidos, **sem dados fabricados**.

Leia [`dataset/README.md`](dataset/README.md) para critérios e qualidade das amostras.

## 2. Treinar, avaliar e exportar pelo Edge Impulse

1. Crie um projeto **da equipe** no Edge Impulse Studio e importe somente os CSVs reais gerados, com rótulo pelo nome do arquivo (`livre`, `aproximando`, `obstaculo`).
2. Configure **Time series**, entrada `dist_cm`, **10 Hz**, janela **2.000 ms**, avanço **500 ms**, bloco de processamento **Raw data** e classificação.
3. Faça divisão treino/teste **por sessão**, evitando vazamento de janelas vizinhas entre conjuntos. Treine e avalie: registre acurácia, matriz de confusão e métricas por classe, incluindo a classe `aproximando`.
4. Exporte a **Arduino library** e instale pelo Arduino IDE. Inclua seus prints em [`edge-impulse/evidencias/`](edge-impulse/evidencias/), os resultados em [`edge-impulse/RESULTADOS.md`](edge-impulse/RESULTADOS.md) e o arquivo ZIP em [`modelo/`](modelo/) se houver direito de distribuição.

Mais detalhes em [`edge-impulse/GUIA.md`](edge-impulse/GUIA.md).

## 3. Gravar e usar o firmware oficial

1. Instale no Arduino IDE as placas **ESP32 by Espressif Systems**, com Arduino-ESP32 core **3.x**, e selecione sua placa **ESP32 clássica**, de acordo com o hardware.
2. Instale a biblioteca gerada do **Edge Impulse pela equipe** via **Sketch → Include Library → Add .ZIP Library**.
3. Abra [`src/esp32/esp32.ino`](src/esp32/esp32.ino) e substitua `#include <carrinho_tinyml_inferencing.h>` pelo cabeçalho exato da biblioteca exportada. O código só compila com uma biblioteca que fornece `run_classifier` e os parâmetros corretos (20 entradas, intervalo de 100 ms, 3 classes).
4. Configure a rede: com `WIFI_SSID` vazio, o firmware cria a rede `Carrinho-CP2`, com senha de demonstração **`trocar123`** (mude antes de divulgar). Conecte o celular e entre em **http://192.168.4.1/**. Se preferir o hotspot do celular, preencha SSID e senha **somente na sua máquina**, não publique credenciais.
5. Com o carrinho apoiado e as rodas levantadas, teste **Manual**. Em seguida, ative **TinyML automático**. Na página web e no Serial Monitor, acompanhe classe, confiança, distância e ação. Coloque objetos à frente e comprove que **a classificação muda o comportamento do motor**.

A decisão automática vem do **modelo Edge Impulse** (`run_classifier`), e não só de um limite de distância. O limite de 8 cm é uma segurança adicional; ele não substitui a inferência para a avaliação.

## Resultados e demonstração

**Pendências reais:** dataset da equipe, treinamento e validação no Edge Impulse, biblioteca exportada, compilação/gravação no ESP32, fotos/prints próprios e vídeo do carrinho reagindo fisicamente. Não há métricas ou resultados experimentais inventados neste repositório.

- [Relatório de treinamento](edge-impulse/RESULTADOS.md)
- [Checklist pela rubrica da FIAP](docs/checklist-entrega.md)
- [Evolução técnica CP1 → CP2](docs/evolucao-cp1-cp2.md)
- [Orientações para a demonstração](demonstracao/README.md)
- [Documentação e diagramas do CP1](docs/)

**Entrega:** link deste repositório GitHub, a seção TinyML deste README, os nomes e RMs, evidências do Edge Impulse e vídeo da demonstração física (após realizar). A nova etapa não exige um repositório separado.
