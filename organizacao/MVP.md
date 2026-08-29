# MVP — Carrinho-Robô | Project-Based Maker Lab

**Início oficial do projeto:** 05/08/2026  
**Disciplina:** Project-Based Maker Lab — FIAP

## 1. Objetivo do MVP

O MVP (Minimum Viable Product) do projeto é um carrinho-robô capaz de se locomover de forma controlada por um celular, utilizando um ESP32 conectado por Wi-Fi e uma interface web simples.

O objetivo é validar primeiro as funções essenciais de movimentação e controle antes de adicionar recursos de segurança, sensoriamento e melhorias de interface.

## 2. Quando o projeto estará minimamente funcional?

O projeto atingiu o estado **minimamente funcional em 22/08/2026**, com a versão **v0.1** do código.

Para ser considerado MVP, o carrinho precisa:

- Ligar e receber alimentação de forma estável;
- Conectar o ESP32 a uma rede Wi-Fi;
- Disponibilizar uma página web acessível pelo celular;
- Movimentar-se para frente;
- Movimentar-se para trás;
- Virar para a esquerda;
- Virar para a direita;
- Parar quando solicitado;
- Permitir controle de velocidade dos motores por PWM.

A implementação dessas funções está representada no código `src/esp32.ino` do repositório.

## 3. Quando o projeto estará concluído?

A previsão de conclusão desta etapa do projeto é **01/09/2026**.

Para ser considerado concluído nesta etapa, além das funções do MVP, o carrinho deverá possuir:

- Sensor ultrassônico HC-SR04 integrado;
- Leitura de distância em centímetros;
- Exibição da distância na interface web;
- Parada automática diante de obstáculos próximos;
- Código organizado em versões v0.1 e v0.2;
- Testes físicos do sensor e dos motores;
- Documentação atualizada no GitHub;
- Planilha de custos do projeto;
- MVP, MoSCoW, Backlog, Dependências e Kanban documentados.

## 4. Critério de sucesso

O projeto será considerado bem-sucedido quando o carrinho conseguir ser controlado pelo celular de forma estável, executar os movimentos básicos, detectar obstáculos frontalmente e interromper o movimento quando houver risco de colisão.

## 5. Evolução planejada

| Versão | Escopo | Situação |
|---|---|---|
| v0.1 | Controle Wi-Fi, WebServer, movimentos e PWM | Concluído |
| v0.2 | HC-SR04, leitura de distância e parada automática | Em andamento |
| Final da etapa | Testes, documentação, organização e evidências | A concluir até 01/09/2026 |
