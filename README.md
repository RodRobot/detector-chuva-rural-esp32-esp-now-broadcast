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

**Um transmissor pode enviar informações para vários receptores simultaneamente.**

## 🧰 Componentes utilizados

### Transmissor
- 1 ESP32 DevKit V1
- 1 Sensor de chuva FC-37
- Cabos de conexão

### Cada receptor
- 1 ESP32
- 1 Buzzer ativo 5 V
- 1 LED
- 1 Transistor BC337
- Resistores de 1 kΩ
- Cabos de conexão

## 🔌 Ligações do projeto

### ESP32 Transmissor

| Componente | ESP32 |
|---|---|
| Sensor FC-37 AO | GPIO 34 |
| Sensor FC-37 VCC | 3,3 V |
| Sensor FC-37 GND | GND |

### ESP32 Receptor

| Componente | ESP32 |
|---|---|
| Controle do buzzer | GPIO 27 |
| LED | GPIO 25 |
| GND | GND comum |

O transistor BC337 é utilizado como chave eletrônica para controlar o buzzer. Utilize uma alimentação adequada para o buzzer e mantenha o GND comum entre os circuitos.

**Consulte o diagrama de ligações disponibilizado junto ao projeto antes de montar o circuito.**

## 📊 Funcionamento do sensor FC-37

O sensor FC-37 possui trilhas metálicas expostas que funcionam como eletrodos.

Quando a placa está seca, a resistência elétrica entre as trilhas tende a ser maior. Quando a água entra em contato com a superfície, a resistência diminui, alterando a tensão na saída analógica AO.

O ESP32 realiza a leitura por meio do conversor analógico-digital (ADC).

### Valores utilizados no código

| Condição | Leitura analógica |
|---|---:|
| Seco | ≥ 3500 |
| Garoa / região intermediária | Entre 2800 e 3500 |
| Chuva detectada | ≤ 2800 |

### Configuração dos limites

```cpp
const int LIMIAR_CHUVA = 2800;
const int LIMIAR_SECO  = 3500;
const int CONFIRMACOES = 3;
```

O projeto utiliza histerese para evitar mudanças constantes de estado quando as leituras ficam próximas dos limites.

- Leitura igual ou inferior a 2800: identifica chuva.
- Leitura igual ou superior a 3500: identifica condição seca.
- Valores entre os limites: mantém o estado anterior.
- Três confirmações consecutivas são utilizadas para validar a mudança de estado.

## 📶 Comunicação ESP-NOW Broadcast

A comunicação utiliza o endereço especial de broadcast:

```cpp
FF:FF:FF:FF:FF:FF
```

Esse endereço permite enviar uma mensagem para todos os dispositivos preparados para recebê-la no mesmo canal.

**Características:**
- Comunicação sem fio entre ESP32.
- Um transmissor e vários receptores.
- Não é necessário cadastrar individualmente cada MAC dos receptores.
- Todos os dispositivos devem utilizar o mesmo canal Wi-Fi.
- O transmissor envia o estado quando ocorre uma mudança e também realiza transmissões periódicas.

A comunicação Broadcast não oferece confirmação individual de recebimento de cada receptor.

## 💻 Requisitos de software

- Arduino IDE 3.3.11
- Suporte para placas ESP32 instalado.
- Biblioteca ESP-NOW disponibilizada pelo pacote ESP32 da Espressif Systems.

## 🚀 Como utilizar

1. Instale o Arduino IDE.
2. Instale o suporte para placas ESP32.
3. Abra o código do transmissor.
4. Selecione a placa ESP32 DevKit V1.
5. Selecione a porta COM correspondente.
6. Faça o upload do código no ESP32 transmissor.
7. Abra o código do receptor.
8. Faça o upload do mesmo código em cada ESP32 receptor compatível.
9. Monte os circuitos conforme o diagrama.
10. Ligue os dispositivos e teste a detecção de chuva.

**Importante:** todos os dispositivos precisam estar configurados para operar no mesmo canal de comunicação.

## 📁 Organização dos arquivos

```text
detector-chuva-rural-esp32-esp-now-broadcast/
│
├── transmissor/
│   └── transmissor.ino
│
├── receptor/
│   └── receptor.ino
│
├── imagens/
│   └── esquema-ligacao.jpg
│
└── README.md
```

## 🎯 Aplicações

Este projeto pode ser utilizado como base para:

- Monitoramento de chuva em propriedades rurais.
- Alertas de chuva em diferentes pontos de uma propriedade.
- Sistemas de automação rural.
- Monitoramento sem fio com ESP32.
- Projetos educacionais de Internet das Coisas (IoT).

## 📺 Vídeo do projeto

Acompanhe os projetos e demonstrações no canal RodRobot:

[[Canal RodRobot no YouTube](https://www.youtube.com/@RodRobot)](https://www.youtube.com/watch?v=dNxa9u7WaWM&t=4s)

## 🌐 Blog RodRobot

Acesse o blog para encontrar outros projetos, tutoriais, códigos e diagramas:

[https://rodrobot.blogspot.com/p/projetos.html](https://rodrobot.blogspot.com/p/projetos.html)

---

**Desenvolvido por RodRobot**

Eletrônica, ESP32, Arduino, IoT e Robótica.


