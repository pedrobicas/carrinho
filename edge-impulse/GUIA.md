# Edge Impulse — roteiro de treinamento com dados do próprio grupo

O Edge Impulse permite importar CSVs de séries temporais e exportar bibliotecas Arduino para inferência embarcada. Consulte também a [documentação oficial](https://docs.edgeimpulse.com/reference/data-ingestion/data-acquisition-format) e [exemplo oficial com CSV e Raw Data](https://docs.edgeimpulse.com/experts/predictive-maintenance-and-defect-detection-projects/fluid-leak-detection-with-flowmeter-seeed-wio-terminal).

## 1. Dataset

1. Adquira `dataset/csv/*.csv` executando o ESP32 REAL (não os arquivos da referência).
2. Execute `py scripts/validar_dataset.py`. Revise amostras, frequência, variabilidade e origem.
3. Abra o Edge Impulse Studio, crie um projeto novo para o grupo e use **Data acquisition → Upload existing data → CSV wizard**.
4. Configure `timestamp` como tempo em milissegundos, `dist_cm` como eixo, inferir rótulo de cada nome de arquivo. Configure intervalo de 100ms/10Hz; confira a prévia do upload.
5. Separe treino/teste de forma balanceada, **por arquivo/sessão**, não dividindo janelas vizinhas entre treino e teste. Prefira aproximadamente 80/20 por classe com 5+ capturas independentes por classe. Registre números exatos obtidos, não apenas uma proporção imaginada.

## 2. Impulse e treino

1. **Create impulse** → **Time series** (janela 2000ms, window increase 500ms, 10Hz, 1 eixo `dist_cm`).
2. Processing block **Raw data** (preserva ordem temporal da aproximação), learning block **Classification**.
3. **Generate features**, inspecione distribuição, exclua amostras claramente inválidas **com justificativa**.
4. Treine uma rede pequena de classificação com a opção de treinamento disponível. Anote camadas, ciclos, learning rate, escala de entrada, versões de treinamento e quaisquer ajustes realizados.
5. Revise precisão, recall/F1 por classe, matriz de confusão e exemplos errados; para `aproximando`, use capturas físicas variadas até melhorar o recall da classe. Uma acurácia global boa pode esconder uma classe totalmente ignorada.
6. **Model testing** com dados reservados e não vistos pelo treino, registre a matriz e as previsões individuais.

## 3. Exportação

1. **Deployment → Arduino library → Build/Download**, escolhendo uma configuração adequada ao ESP32. Verifique requisitos e licença do plano Edge Impulse utilizado.
2. Instale o ZIP exportado no Arduino IDE. Troque o `#include` da aplicação CP2 pelo **nome exato** do `.h` da biblioteca gerada, sem renomear arbitrariamente a lib.
3. Confira no arquivo `model-parameters/model_metadata.h` da biblioteca se:
   - `EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE == 20`
   - `EI_CLASSIFIER_INTERVAL_MS == 100`
   - `EI_CLASSIFIER_LABEL_COUNT == 3`
   - rótulos finais `livre`, `aproximando`, `obstaculo` (ordem não é importante para a ação, desde que os nomes sejam iguais).
4. Grave o firmware em `src/esp32/`. Em modo TinyML, ele lê a distância tratada, alimenta janela de 20 leituras, executa `run_classifier` e transforma a classe prevista em PWM/parada.
5. Teste as classes no carrinho físico **com os motores realmente executando a ação**, não apenas saída serial.

## 4. Evidências obrigatórias

Salve capturas **do seu próprio projeto** em `edge-impulse/evidencias/`, por exemplo:

- `01_aquisicao_csv.png` — arquivos e 3 classes;
- `02_divisao_treino_teste.png` — sessões separadas;
- `03_impulse_10hz_raw.png` — janela/intervalo/blocos;
- `04_treinamento.png` — treinamento e hiperparâmetros;
- `05_matriz_confusao.png` — acurácia por classe;
- `06_model_testing.png` — teste independente;
- `07_deployment.png` — biblioteca Arduino exportada;
- `08_esp32_serial.png` — log REAL de inferência no microcontrolador.

Complete [`RESULTADOS.md`](RESULTADOS.md) com valores obtidos. Até isso ocorrer, NÃO relatar como concluído.
