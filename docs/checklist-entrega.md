# Checklist CP2 — rubrica da FIAP

- [x] Preservar documentação e materiais do CP1; atualizar o sketch principal (o CP1 fica no histórico Git)
- [x] Implementar leitura e filtro HC-SR04 em sketch dedicado
- [x] Criar exportação de CSV a partir da serial real (ferramenta pronta, coleta pendente)
- [ ] **Coletar amostras reais da equipe nas três classes** e guardar em `dataset/csv/`
- [ ] Validar CSVs e preencher as contagens no README e resultados
- [ ] Criar projeto próprio no Edge Impulse e fazer upload dos CSVs
- [ ] Documentar split treino/teste, Impulse, Raw Data, arquitetura e treinamento
- [ ] Testar modelo em dados separados e guardar matriz de confusão/F1 por classe
- [ ] Capturar prints próprios em `edge-impulse/evidencias/`
- [ ] Exportar biblioteca Arduino e instalar no Arduino IDE (licença apropriada)
- [x] Escrever integração de `run_classifier()` e comandos aos motores baseada nas classes
- [ ] Compilar e enviar o firmware para o ESP32 físico; confirmar pinos e alimentação
- [ ] Mostrar sensor → inferência → classe → ação REAL no motor
- [ ] Gravar vídeo e colocar arquivo/link em `demonstracao/` e README
- [ ] Fazer commits separados para coleta/treinamento/inferência/testes (ver comandos abaixo)
- [ ] Conferir nomes/RMs com o grupo, colar link do GitHub e seção do README referente a TinyML e caminho `src/esp32/` na tarefa

### Sugestão de commits reais (não falsificar histórico)

```bash
git add src/coleta scripts dataset/README.md
git commit -m "feat(cp2): preparar aquisicao HC-SR04 e CSV"
# Somente depois de coletar os dados:
git add dataset/csv
git commit -m "data(cp2): adicionar medicoes reais do carrinho"
# Somente depois de TREINAR e gerar suas proprias evidencias:
git add edge-impulse modelo
git commit -m "docs(cp2): registrar treino e avaliacao Edge Impulse"
# Depois de validar o firmware no carrinho:
git add src/esp32 demonstracao README.md
git commit -m "feat(cp2): integrar inferencia TinyML ao controle de motores"
```

> Não substitua o histórico antigo nem invente commits retroativos. Ao copiar os arquivos deste pacote para o clone já existente, o histórico CP1 permanece. Um ZIP do GitHub não contém o `.git` para preservar automaticamente os commits.
