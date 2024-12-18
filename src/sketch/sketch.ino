#include <ArduinoJson.h>
#include <ArduinoJson.hpp>
#include <Arduino_JSON.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "GoogleSheets.h"
#include "rfid.h"
#include "biometria.h"
#include <Adafruit_Fingerprint.h>
#include "ControlLEDs.h"
#include "rele.h"
#include <SPI.h>
#include <PubSubClient.h>
#include <string>
#include "controllButton.h"
#include "buzzer.h"
#include "lcd.h"
#include "teclado.h"
#include "conexao.h"
#include "globals.h"

// Configurações de Wi-Fi e URL do Google Sheets
const char *ssid = "Sophia's Galaxy";
const char *password = "sophia05";
GoogleSheets googleSheets("https://script.google.com/macros/s/AKfycbwaUauLawZlvHnaYk1yeUHD2BqgWP513CjSMEu1EWqlsCwnAdDqepMA5qxlwTFJRlhQTA/exec");

// MQTT Broker
const char *mqtt_broker = "wss://36d9e00a808c47b8b761d63a78047315.s1.eu.hivemq.cloud:8884/mqtt";
const char *mqtt_username = "GustavoBrabo";
const char *mqtt_password = "Astalavista123";
const char *topico = "apontech";
const int mqtt_port = 8883;
WiFiClientSecure espClient;
PubSubClient client(espClient);

// Definições de pinos
const int PINO_RELE = 2;
const int SS_PIN = 5;   // Pino SS do RFID
const int RST_PIN = 4;  // Pino RST do RFID
const int BOTAO_PIN = 35;
const int PINO_RX_BIOMETRIA = 16;
const int PINO_TX_BIOMETRIA = 17;
const int LED_VERDE = 25;
const int LED_VERMELHO = 26;
const int LDR_PIN = 33;
const int BUZZER_PIN = 27;

// Instâncias de componentes usando as bibliotecas
LCD lcd;
Rele rele(PINO_RELE, &lcd);
Buzzer buzzer(BUZZER_PIN);
ControlLEDs ledVerde(LED_VERDE);
ControlLEDs ledVermelho(LED_VERMELHO);
Conexao conexao(ssid, password, mqtt_broker, mqtt_port, mqtt_username, mqtt_password, topico);
Biometria biometria(Serial2, PINO_RELE, &lcd, &ledVermelho, &ledVerde);
RFID rfid(SS_PIN, RST_PIN, BOTAO_PIN, &rele, &lcd, &ledVermelho, &ledVerde, &googleSheets, &conexao, &buzzer);
Teclado teclado(PINO_RELE, &lcd, &ledVermelho, &ledVerde, &googleSheets, &conexao, &buzzer);

// Declaração de variáveis para controle de componentes
static unsigned long tempoAtual;
String modoAcesso;
String senhaAtual = "";
bool offlineMode = 0;
static unsigned long lastKeyPressTime = 0;
const unsigned long debounceDelay = 200;  // Delay para debounce em milissegundos
static char lastPressedKey = '\0';

// Função para substituir o delay por millis
void wait(int tempoDelay) {
  unsigned long tempoInicial = millis();
  tempoAtual = millis();
  while (tempoAtual - tempoInicial < tempoDelay) {
    tempoAtual = millis();
  }
}

// Função de leitura do monitor serial
String lerSerial() {
  String comando = "";
  while (Serial.available()) {
    char c = Serial.read();
    if (c != '\n') {
      comando += c;
    }
  }
  return comando;
}

// Função que permite a seleção do modo a ser cadastrado
void escolherFormaDeAcesso() {
  exibirMenu();
  bool escolhaFeita = false;
  while (!escolhaFeita) {
    if (Serial.available()) {
      String comando = lerSerial();
      if (comando == "D") {
        lcd.clear();
        lcd.print("Modo: Digital");
        wait(1000);
        cadastrarDigital();
        escolhaFeita = true;
      } else if (comando == "R") {
        lcd.clear();
        lcd.print("Modo: RFID");
        wait(1000);
        rfid.cadastrarCartao();
        ultimaInteracaoLCD = millis();
        escolhaFeita = true;
      } else if (comando == "L") {
        lcd.clear();
        lcd.print("Lendo cartoes...");
        String uids = rfid.lerTodosCartoesCadastrados();
        Serial.println("Cartões cadastrados: " + uids);
        lcd.clear();
        lcd.print("Cartoes lidos");
        wait(2000);
        escolhaFeita = true;
      } else if (comando == "E") {
        lcd.clear();
        lcd.print("Excluir todos");
        lcd.setCursor(0, 1);
        lcd.print("cartoes? S/N");

        while (true) {
          if (Serial.available()) {
            String confirmacao = lerSerial();
            if (confirmacao == "S") {
              if (rfid.deletarCartao()) {
                Serial.println("Todos os cartões excluídos com sucesso.");
                lcd.clear();
                lcd.print("Todos cartoes");
                lcd.setCursor(0, 1);
                lcd.print("excluidos");
              }
              wait(2000);
              break;
            } else if (confirmacao == "N") {
              Serial.println("Exclusão cancelada.");
              lcd.clear();
              lcd.print("Exclusao");
              lcd.setCursor(0, 1);
              lcd.print("cancelada");
              wait(2000);
              break;
            }
          }
        }
        escolhaFeita = true;

      } else if (comando == "X") {
        Serial.println("Operação cancelada. Retornando ao menu...");
        return;
      }
    }
  }
}

// Exibe o menu no LCD e no monitor Serial
void exibirMenu() {
  lcd.clear();
  lcd.print("Modo de Acesso:");
  lcd.setCursor(0, 1);
  lcd.print("D=Digital R=RFID");
  Serial.println("Escolha o modo de acesso:");
  Serial.println("D - Cadastrar Digital");
  Serial.println("R - Cadastrar RFID");
  Serial.println("L - Listar Cartões");
  Serial.println("E - Excluir Cartão");
  Serial.println("X - Cancelar");

  modoAcesso = "";
  ultimaInteracaoLCD = millis();
}

// Cria um objeto button da classe ControllButton para ativar a função escolherFormaDeAcesso
ControllButton button(BOTAO_PIN, escolherFormaDeAcesso);

// Função que permite cadastrar uma nova digital
void cadastrarDigital() {
  lcd.clear();
  lcd.print("Cadastro Digital:");
  if (biometria.cadastrarDigital()) {
    Serial.println("Digital cadastrada com sucesso.");
    lcd.clear();
    lcd.print("Digital cadastrada");
    wait(2000);
  } else {
    Serial.println("Falha no cadastro da digital.");
    lcd.clear();
    lcd.print("Erro no cadastro!");
    wait(2000);
  }
}

// Função executada quando o acesso é liberado
void liberarAcesso() {
  rele.destrancar();
  ledVerde.ligarLED();
  buzzer.ligarBuzzer(1000, 50);
  tempoDestrancado = millis();
  Serial.println("Acesso concedido.");
  lcd.clear();
  lcd.print("Acesso concedido!");
  ultimaInteracaoLCD = millis();
}

// Função executada quando o acesso é negado
void negarAcesso() {
  ledVermelho.ligarLED();
  ultimaInteracaoLEDVermelho = millis();
  buzzer.ligarBuzzer(1000, 50);
}

// Função que lê as mensagens enviadas no broker MQTT
void callback(char *topic, byte *message, unsigned int length) {
  Serial.print("Mensagem recebida no tópico: ");
  Serial.println(topico);

  String messageTemp;
  for (int i = 0; i < length; i++) {
    messageTemp += (char)message[i];
  }
  Serial.println("Mensagem: " + messageTemp);

  if (messageTemp == "Cadastro Biometria") {
    cadastrarDigital();
  } else if (messageTemp == "Cadastro RFID") {
    rfid.cadastrarCartao();
  }
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(57600, SERIAL_8N1, PINO_RX_BIOMETRIA, PINO_TX_BIOMETRIA);
  SPI.begin();
  rfid.RFIDBegin();
  rfid.initEEPROM();
  ledVerde.begin();
  ledVermelho.begin();
  biometria.inicializar();
  button.beginButton();

  conexao.conectarWiFi();

  lcd.inicializar();
  lcd.clear();
  lcd.mensagemInicial();

  client.setCallback(callback);

  teclado.inicializar();

  Serial.println("Sistema pronto. Comandos:");
  Serial.println("No menu de seleção:");
  Serial.println("D - Cadastrar Digital");
  Serial.println("R - Cadastrar RFID");
  Serial.println("X - Cancelar");
  Serial.println("\nAo inserir senha:");
  Serial.println("Envie números");
  Serial.println("# para confirmar");
  Serial.println("* para apagar último dígito");
  Serial.println("X para cancelar");
}

void loop() {
  client.loop();
  // conexao.reconectar();

  rele.atualizar(tempoDestrancado);
  ledVerde.atualizarLED(ultimaInteracaoLEDVerde);
  ledVermelho.atualizarLED(ultimaInteracaoLEDVermelho);
  lcd.atualizarDisplay(ultimaInteracaoLCD);

  button.checkButton();

  validarAcessoDigital();
  rfid.validarAcessoRFID();
  teclado.validarAcessoSenhaTeclado();
}