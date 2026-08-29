# Backlog — Carrinho-Robô | Project-Based Maker Lab

**Período do projeto:** 05/08/2026 a 01/09/2026

O backlog abaixo organiza as principais atividades do projeto, seus responsáveis, prioridades, dependências e situação atual.

## Backlog do projeto

| ID | Tarefa | Responsável(is) | Prioridade | Dependência | Status |
|---|---|---|---|---|---|
| B01 | Definir proposta e requisitos gerais do carrinho | Pedro Bicas | Alta | — | Concluído |
| B02 | Definir dimensões e requisitos mecânicos | Felipe Terra | Alta | B01 | Concluído |
| B03 | Elaborar croqui e organização física do chassi | Gabriel Doms | Alta | B01, B02 | Concluído |
| B04 | Definir arquitetura eletrônica e alimentação | Bryan Willian | Alta | B01 | Concluído |
| B05 | Elaborar diagramas de conexão e alimentação | Bryan Willian, Gabriel Doms | Alta | B04 | Concluído |
| B06 | Organizar documentação inicial no GitHub | Lucas Vassão | Média | B01–B05 | Concluído |
| B07 | Implementar controle dos motores com ESP32 e L298N | Pedro Bicas | Alta | B04, B05 | Concluído |
| B08 | Implementar servidor web e controle via Wi-Fi | Pedro Bicas | Alta | B07 | Concluído |
| B09 | Implementar comandos Frente, Ré, Esquerda, Direita e Parar | Pedro Bicas | Alta | B07, B08 | Concluído |
| B10 | Implementar controle de velocidade PWM | Pedro Bicas | Média | B07 | Concluído |
| B11 | Realizar montagem e testes básicos do hardware | Gabriel Doms, Felipe Terra | Alta | B03, B04, B07 | Concluído |
| B12 | Registrar evidência em vídeo do funcionamento | Gabriel Doms | Média | B11 | Concluído |
| B13 | Elaborar planilha de custos com preços, quantidades e links | Lucas Vassão, Pedro Bicas | Média | B01–B05 | Concluído |
| B14 | Instalar e conectar o HC-SR04 ao ESP32 | Bryan Willian, Felipe Terra | Alta | B04, B11 | Em andamento |
| B15 | Implementar leitura de distância do HC-SR04 | Pedro Bicas | Alta | B14 | Em andamento |
| B16 | Exibir a distância na interface web | Pedro Bicas | Média | B15 | Em andamento |
| B17 | Implementar parada automática a 20 cm | Pedro Bicas, Felipe Terra | Alta | B15 | Em andamento |
| B18 | Testar sensor, motores e parada automática fisicamente | Felipe Terra, Gabriel Doms | Alta | B14–B17 | A fazer |
| B19 | Separar código em versões v0.1 e v0.2 | Pedro Bicas | Média | B15–B17 | A fazer |
| B20 | Atualizar README e documentação para a configuração final | Lucas Vassão, Pedro Bicas | Alta | B18, B19 | A fazer |
| B21 | Criar MVP, MoSCoW, Backlog e Kanban | Todos | Alta | B01–B20 | Em andamento |
| B22 | Revisão final e validação da entrega no GitHub | Todos | Alta | B18–B21 | A fazer |

# Dependências

As atividades do projeto possuem uma ordem lógica. As principais dependências são:

1. **Requisitos → projeto mecânico e eletrônico**  
   Antes da montagem, foi necessário definir dimensões, componentes e forma de controle.

2. **Arquitetura eletrônica → montagem**  
   A montagem depende da definição das conexões entre ESP32, L298N, motores e alimentação.

3. **Montagem eletrônica → software de controle**  
   Os comandos só podem ser validados quando motores e driver estão corretamente conectados.

4. **Controle dos motores → interface Wi-Fi**  
   A interface web depende das funções de movimentação já implementadas no ESP32.

5. **Instalação do HC-SR04 → leitura de distância**  
   O sensor deve estar conectado corretamente antes da validação do código de leitura.

6. **Leitura do sensor → parada automática**  
   A lógica de segurança depende de medições confiáveis de distância.

7. **v0.2 funcional → testes finais → documentação final**  
   A documentação definitiva deve representar exatamente a versão física e de software testada.

## Fluxo simplificado de dependências

```text
Requisitos
   ↓
Projeto mecânico + arquitetura eletrônica
   ↓
Montagem física
   ↓
Controle dos motores
   ↓
Servidor Web / Wi-Fi
   ↓
MVP v0.1
   ↓
Instalação HC-SR04
   ↓
Leitura de distância
   ↓
Parada automática
   ↓
Testes da v0.2
   ↓
Documentação e entrega final
```
