
/*
  ============================================================
  Projeto: Alerta de Chuva com ESP-NOW Broadcast
  Dispositivo: ESP32 1 - TRANSMISSOR
  Placa: ESP32 DevKit V1 (WROOM-32)
  Sensor: FC-37 / YL-83
  Plataforma: Arduino IDE 3.3.11
  Comunicacao: ESP-NOW Broadcast
  Funcao: Detectar chuva e enviar alerta para dois ESP32
  ============================================================
*/

// -------------------- BIBLIOTECAS ----------------------------

#include <WiFi.h>                    // Comunicacao Wi-Fi
#include <esp_now.h>                 // Comunicacao ESP-NOW
#include <esp_wifi.h>                // Configuracao do canal Wi-Fi

// -------------------- CONFIGURACAO ---------------------------

#define PINO_SENSOR 34               // Entrada analogica AO
#define CANAL_ESPNOW 1               // Canal Wi-Fi utilizado

const int LIMIAR_CHUVA = 2800;        // Limite para detectar chuva
const int LIMIAR_SECO = 3500;         // Limite para encerrar chuva

const int CONFIRMACOES = 3;           // Leituras consecutivas

const unsigned long INTERVALO_LEITURA = 500;  // Leitura a cada 500 ms
const unsigned long INTERVALO_ENVIO = 3000;   // Broadcast a cada 3 s

// -------------------- ENDERECO BROADCAST ---------------------

uint8_t enderecoBroadcast[] = {
  0xFF, 0xFF, 0xFF,                // Endereco de broadcast
  0xFF, 0xFF, 0xFF
};

// -------------------- ESTRUTURA DA MENSAGEM ------------------

typedef struct __attribute__((packed)) {

  uint32_t identificador;            // Identificacao do projeto
  uint8_t estadoChuva;               // 1 = chuva / 0 = seco
  uint32_t sequencia;                // Numero sequencial

} MensagemChuva;

MensagemChuva mensagem;              // Pacote de transmissao

// -------------------- VARIAVEIS DE CONTROLE ------------------

bool chovendo = false;               // Estado atual da chuva
bool estadoCandidato = false;        // Novo estado em verificacao

int leiturasConsecutivas = 0;        // Contador de confirmacoes
int valorSensor = 0;                 // Valor analogico do sensor

uint32_t contadorSequencia = 0;       // Contador de mensagens

unsigned long tempoLeitura = 0;      // Controle das leituras
unsigned long tempoEnvio = 0;        // Controle das transmissoes

// -------------------- LEITURA DO SENSOR ----------------------

int lerSensor() {

  long soma = 0;                     // Soma das amostras

  for (int i = 0; i < 10; i++) {

    soma += analogRead(PINO_SENSOR); // Leitura analogica

    delay(5);                        // Pequeno intervalo
  }

  return soma / 10;                  // Retorna a media
}

// -------------------- ENVIO BROADCAST ------------------------

void enviarMensagem() {

  mensagem.identificador = 0x524F4441;  // Identificador RODA
  mensagem.estadoChuva = chovendo ? 1 : 0; // Estado da chuva
  mensagem.sequencia = ++contadorSequencia; // Numero da mensagem

  esp_err_t resultado = esp_now_send(
    enderecoBroadcast,               // Destino: todos
    (uint8_t *)&mensagem,            // Dados da mensagem
    sizeof(mensagem)                 // Tamanho do pacote
  );

  if (resultado == ESP_OK) {

    Serial.print("Broadcast enviado: ");

    if (chovendo) {

      Serial.println("CHUVA_DETECTADA");

    } else {

      Serial.println("CHUVA_ENCERRADA");
    }

    Serial.print("Sequencia: ");
    Serial.println(contadorSequencia);

  } else {

    Serial.print("Erro no envio: ");
    Serial.println(resultado);
  }
}

// -------------------- INICIALIZACAO ESP-NOW ------------------

void iniciarESPNow() {

  WiFi.mode(WIFI_STA);               // Modo estacao
  WiFi.disconnect();                 // Sem roteador

  esp_err_t canal = esp_wifi_set_channel(
    CANAL_ESPNOW,                    // Canal definido
    WIFI_SECOND_CHAN_NONE            // Sem canal secundario
  );

  if (canal != ESP_OK) {

    Serial.println("Erro ao configurar canal Wi-Fi");
    while (true) delay(1000);
  }

  Serial.print("MAC transmissor: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {

    Serial.println("Erro ao iniciar ESP-NOW");
    while (true) delay(1000);
  }

  esp_now_peer_info_t peerInfo = {}; // Configuracao do destino

  memcpy(
    peerInfo.peer_addr,
    enderecoBroadcast,
    6
  );

  peerInfo.channel = CANAL_ESPNOW;   // Mesmo canal
  peerInfo.ifidx = WIFI_IF_STA;      // Interface Wi-Fi
  peerInfo.encrypt = false;          // Sem criptografia

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {

    Serial.println("Erro ao adicionar Broadcast");
    while (true) delay(1000);
  }

  Serial.println("ESP-NOW Broadcast iniciado!");
}

// -------------------- VERIFICACAO DA CHUVA -------------------

void verificarChuva() {

  bool novoEstado = chovendo;        // Mantem estado anterior

  if (!chovendo && valorSensor <= LIMIAR_CHUVA) {

    novoEstado = true;               // Possivel inicio da chuva

  } else if (chovendo && valorSensor >= LIMIAR_SECO) {

    novoEstado = false;              // Possivel fim da chuva
  }

  // Verifica se o estado mudou
  if (novoEstado != chovendo) {

    if (novoEstado != estadoCandidato) {

      estadoCandidato = novoEstado;
      leiturasConsecutivas = 1;

    } else {

      leiturasConsecutivas++;
    }

    // Confirma a mudanca apos tres leituras
    if (leiturasConsecutivas >= CONFIRMACOES) {

      chovendo = estadoCandidato;
      leiturasConsecutivas = 0;

      Serial.println();
      Serial.println("================================");

      if (chovendo) {

        Serial.println("CHUVA DETECTADA!");

      } else {

        Serial.println("CHUVA ENCERRADA!");
      }

      Serial.println("================================");

      enviarMensagem();              // Envia novo estado
      tempoEnvio = millis();         // Reinicia intervalo
    }

  } else {

    leiturasConsecutivas = 0;        // Zera confirmacoes
  }
}

// -------------------- SETUP ----------------------------------

void setup() {

  Serial.begin(115200);              // Inicializa serial

  pinMode(PINO_SENSOR, INPUT);       // Configura entrada AO

  analogReadResolution(12);          // ADC de 12 bits

  Serial.println();
  Serial.println("================================");
  Serial.println(" RODROBOT - ALERTA DE CHUVA");
  Serial.println(" ESP32 TRANSMISSOR");
  Serial.println("================================");

  iniciarESPNow();                   // Inicia comunicacao
}

// -------------------- LOOP -----------------------------------

void loop() {

  unsigned long agora = millis();    // Tempo atual

  // Realiza leitura periodica
  if (agora - tempoLeitura >= INTERVALO_LEITURA) {

    tempoLeitura = agora;

    valorSensor = lerSensor();       // Leitura do sensor

    Serial.print("Leitura AO: ");
    Serial.print(valorSensor);

    Serial.print(" | Estado: ");

    Serial.println(chovendo ? "CHUVA" : "SECO");

    verificarChuva();                // Analisa estado
  }

  // Reenvia o estado atual periodicamente
  if (agora - tempoEnvio >= INTERVALO_ENVIO) {

    tempoEnvio = agora;

    enviarMensagem();                // Broadcast periodico
  }
}
