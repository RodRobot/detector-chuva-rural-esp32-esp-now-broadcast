
/*
  ============================================================
  Projeto: Alerta de Chuva com ESP-NOW Broadcast
  Dispositivo: ESP32 2 - RECEPTOR 1
  Placa: ESP32 DevKit V1 (WROOM-32)
  Comunicacao: ESP-NOW Broadcast
  Plataforma: Arduino IDE 3.3.11
  Funcao: Receber alerta de chuva e acionar LED e buzzer
  ============================================================
*/

// -------------------- BIBLIOTECAS ----------------------------

#include <WiFi.h>                    // Comunicacao Wi-Fi
#include <esp_now.h>                 // Comunicacao ESP-NOW
#include <esp_wifi.h>                // Configuracao do canal

// -------------------- CONFIGURACAO ---------------------------

#define PINO_BUZZER 27               // Controle do transistor
#define PINO_LED 25                  // LED indicador de chuva

#define CANAL_ESPNOW 1               // Mesmo canal do transmissor

#define IDENTIFICADOR 0x524F4441     // Identificacao do projeto

// -------------------- ESTRUTURA DA MENSAGEM ------------------

typedef struct __attribute__((packed)) {

  uint32_t identificador;            // Identificacao da mensagem
  uint8_t estadoChuva;               // 1 = chuva / 0 = seco
  uint32_t sequencia;                // Numero sequencial

} MensagemChuva;

// -------------------- VARIAVEIS DE CONTROLE ------------------

volatile bool novaMensagem = false; // Indica mensagem recebida
volatile uint8_t estadoRecebido = 0; // Estado da chuva

volatile uint32_t sequenciaRecebida = 0; // Sequencia recebida

// -------------------- CALLBACK DE RECEPCAO -------------------

void receberDados(
  const esp_now_recv_info_t *informacao,
  const uint8_t *dados,
  int tamanho
) {

  // Verifica o tamanho da mensagem
  if (tamanho != sizeof(MensagemChuva)) {
    return;
  }

  MensagemChuva pacote;

  memcpy(&pacote, dados, sizeof(pacote));

  // Confere a identificacao do projeto
  if (pacote.identificador != IDENTIFICADOR) {
    return;
  }

  // Confere se o estado e valido
  if (pacote.estadoChuva > 1) {
    return;
  }

  // Armazena os dados recebidos
  estadoRecebido = pacote.estadoChuva;
  sequenciaRecebida = pacote.sequencia;

  novaMensagem = true;
}

// -------------------- INICIALIZACAO ESP-NOW ------------------

void iniciarESPNow() {

  WiFi.mode(WIFI_STA);               // Modo estacao
  WiFi.disconnect();                 // Sem roteador

  esp_err_t canal = esp_wifi_set_channel(
    CANAL_ESPNOW,                    // Canal do transmissor
    WIFI_SECOND_CHAN_NONE            // Sem canal secundario
  );

  if (canal != ESP_OK) {

    Serial.println("Erro ao configurar canal Wi-Fi");
    while (true) delay(1000);
  }

  Serial.print("MAC receptor 1: ");
  Serial.println(WiFi.macAddress());

  // Inicializa ESP-NOW
  if (esp_now_init() != ESP_OK) {

    Serial.println("Erro ao iniciar ESP-NOW");
    while (true) delay(1000);
  }

  // Registra funcao de recebimento
  esp_now_register_recv_cb(receberDados);

  Serial.println("ESP-NOW iniciado!");
  Serial.println("Aguardando mensagens Broadcast...");
}

// -------------------- SETUP ----------------------------------

void setup() {

  Serial.begin(115200);              // Inicializa serial

  pinMode(PINO_BUZZER, OUTPUT);      // Configura buzzer
  pinMode(PINO_LED, OUTPUT);        // Configura LED

  digitalWrite(PINO_BUZZER, LOW);   // Buzzer desligado
  digitalWrite(PINO_LED, LOW);      // LED desligado

  Serial.println();
  Serial.println("================================");
  Serial.println(" RODROBOT - ALERTA DE CHUVA");
  Serial.println(" ESP32 RECEPTOR 1");
  Serial.println("================================");

  iniciarESPNow();                   // Inicia comunicacao
}

// -------------------- LOOP -----------------------------------

void loop() {

  // Verifica se chegou uma nova mensagem
  if (novaMensagem) {

    // Copia os dados recebidos para variaveis locais
    noInterrupts();

    uint8_t estado = estadoRecebido;
    uint32_t sequencia = sequenciaRecebida;

    novaMensagem = false;

    interrupts();

    Serial.print("Mensagem recebida - Sequencia: ");
    Serial.println(sequencia);

    // Verifica o estado da chuva
    if (estado == 1) {

      digitalWrite(PINO_BUZZER, HIGH); // Liga buzzer
      digitalWrite(PINO_LED, HIGH);    // Acende LED

      Serial.println("CHUVA DETECTADA!");
      Serial.println("BUZZER LIGADO!");
      Serial.println("LED ACESO!");

    } else {

      digitalWrite(PINO_BUZZER, LOW);  // Desliga buzzer
      digitalWrite(PINO_LED, LOW);     // Apaga LED

      Serial.println("CHUVA ENCERRADA!");
      Serial.println("BUZZER DESLIGADO!");
      Serial.println("LED APAGADO!");
    }

    Serial.println("--------------------------------");
  }

}
