# MoSCoW — Carrinho-Robô | Project-Based Maker Lab

A técnica MoSCoW foi utilizada para priorizar as funcionalidades do projeto e definir o que é indispensável para o funcionamento do carrinho e o que pode ser implementado como evolução.

## Must Have — Obrigatório

Funcionalidades essenciais para que o projeto cumpra seu objetivo.

| Funcionalidade | Justificativa |
|---|---|
| Controle do carrinho pelo celular via Wi-Fi | Forma principal de controle sem fio do projeto |
| Interface web hospedada pelo ESP32 | Permite controlar o carrinho sem aplicativo adicional |
| Movimento para frente | Função básica de locomoção |
| Movimento para trás | Necessário para manobra e recuo |
| Virar à esquerda | Necessário para navegação |
| Virar à direita | Necessário para navegação |
| Comando de parada | Item essencial de controle e segurança |
| Acionamento dos motores pelo L298N | Necessário para controlar direção dos motores |
| Controle de velocidade por PWM | Permite controlar a potência enviada aos motores |
| Alimentação móvel do carrinho | Necessária para funcionamento sem conexão física com computador |
| Integração do HC-SR04 | Requisito da evolução v0.2 do projeto |
| Leitura da distância do obstáculo | Permite utilizar efetivamente o sensor ultrassônico |

## Should Have — Deveria ter

Funcionalidades importantes, mas que não impedem o MVP básico de funcionar.

| Funcionalidade | Justificativa |
|---|---|
| Parada automática diante de obstáculo | Aumenta a segurança e utiliza o sensor de forma prática |
| Distância exibida na interface web | Facilita testes e demonstração do sensor |
| Interface responsiva para celular | Melhora a experiência de controle |
| Indicação visual de obstáculo | Facilita identificar situações de risco |
| Mensagens de diagnóstico pelo Serial Monitor | Facilita testes e manutenção |

## Could Have — Poderia ter

Melhorias interessantes para versões futuras.

| Funcionalidade | Justificativa |
|---|---|
| Desvio autônomo de obstáculos | Evolução do sistema de sensoriamento |
| Indicador de nível de bateria | Facilitaria o acompanhamento da alimentação |
| LED ou buzzer de alerta | Feedback adicional quando houver obstáculo |
| Modo ponto de acesso do próprio ESP32 | Eliminaria a necessidade de hotspot externo |
| Histórico de medições do sensor | Permitiria visualizar dados durante os testes |

## Won't Have — Não será implementado nesta etapa

Funcionalidades que estão fora do escopo atual.

| Funcionalidade | Motivo |
|---|---|
| Câmera | Aumentaria custo e complexidade sem ser necessária ao objetivo atual |
| GPS | Não é necessário para o ambiente de testes do carrinho |
| Controle pela internet/cloud | O controle local via Wi-Fi atende ao projeto |
| Aplicativo mobile nativo | A interface web já funciona pelo celular |
| Inteligência artificial | Não é necessária para esta etapa |
| Visão computacional | Fora do escopo do MVP atual |
