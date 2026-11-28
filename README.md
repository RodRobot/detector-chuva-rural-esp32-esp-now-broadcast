# 🌧️ Detector de Chuva Rural com ESP32 e ESP-NOW Broadcast

Projeto desenvolvido pela **RodRobot** para detectar a presença de chuva utilizando o sensor FC-37 e transmitir alertas sem fio para vários dispositivos ESP32 por meio da comunicação ESP-NOW Broadcast.

O sistema utiliza um ESP32 como transmissor, conectado ao sensor de chuva, e vários ESP32 como receptores. Quando a chuva é detectada, os receptores acionam um LED e um buzzer, permitindo criar um sistema de alerta distribuído para aplicações em áreas rurais.

## 📡 Como funciona o projeto

O sistema é dividido em duas partes:

### 1. ESP32 Transmissor

- Utiliza o sensor de chuva FC-37.
- Realiza a leitura analógica pelo GPIO 34.
- Analisa os valores recebidos pelo sensor.
- Identifica as condições de seco ou chuva.
- Envia as informações utilizando ESP-NOW Broadcast.

### 2. ESP32 Receptores

- Recebem as mensagens enviadas pelo transmissor.
- Não precisam cadastrar individualmente o endereço MAC do transmissor.
- Acionam um LED e um buzzer quando recebem o aviso de chuva.
- Podem ser instalados em diferentes pontos da propriedade, respeitando o alcance da comunicação sem fio.

**Um transmissor pode
