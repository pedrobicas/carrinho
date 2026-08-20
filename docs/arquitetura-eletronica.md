# Arquitetura Eletrônica

## Controlador principal

O ESP32-C3 Super Mini será responsável por:

- criar ou participar de uma rede Wi-Fi;
- disponibilizar a interface de controle no celular;
- interpretar os comandos do usuário;
- gerar os sinais de direção dos motores;
- gerar PWM para controle de velocidade;
- comandar o TB6612FNG.

## Driver de motores

Será utilizado um TB6612FNG, que possui dois canais independentes de ponte H:

- Canal A: motor esquerdo;
- Canal B: motor direito.

Cada motor pode ser comandado nos dois sentidos e por PWM.

## Distribuição de sinais

A pinagem definitiva será definida durante a montagem, respeitando os GPIOs disponíveis do ESP32-C3 e evitando pinos com funções de boot quando necessário.

Uma distribuição lógica prevista é:

| Sinal | Destino |
|---|---|
| AIN1 | Direção motor esquerdo |
| AIN2 | Direção motor esquerdo |
| PWMA | Velocidade motor esquerdo |
| BIN1 | Direção motor direito |
| BIN2 | Direção motor direito |
| PWMB | Velocidade motor direito |
| STBY | Habilitação do TB6612FNG |

## Comunicação sem fio

O controle será realizado por Wi-Fi. A primeira versão poderá utilizar o ESP32-C3 em modo Access Point, criando sua própria rede local. O celular se conecta a essa rede e acessa uma interface web hospedada pelo próprio microcontrolador.

Não é necessária conexão com a Internet para o funcionamento básico.
