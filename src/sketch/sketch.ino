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
const int LED_VERDE = 26;
const int LED_VERMELHO = 25;
const int LDR_PIN = 33;
const int BUZZER_PIN = 27;

// Instâncias de componentes usando as bibliotecas
Teclado teclado;
LCD lcd;
Rele rele(PINO_RELE, &lcd);
RFID rfid(SS_PIN, RST_PIN, BOTAO_PIN, &rele, &lcd);
Buzzer buzzer(BUZZER_PIN);
ControlLEDs ledVerde(LED_VERDE);
ControlLEDs ledVermelho(LED_VERMELHO);
Biometria biometria(Serial2, PINO_RELE, &lcd, &ledVermelho);
Conexao conexao(ssid, password, mqtt_broker, mqtt_port, mqtt_username, mqtt_password, topico);

// Declaração de variáveis para controle de componentes
static unsigned long lastInteractionTime;
static unsigned long tempoDestrancado;
static unsigned long tempoAtual;
static unsigned long tempoLEDVermelho;
static unsigned long tempoBuzzer;
String modoAcesso;
String senhaAtual = "";
bool offlineMode = 0;
static unsigned long lastKeyPressTime = 0;
const unsigned long debounceDelay = 200;  // Delay para debounce em milissegundos
static char lastPressedKey = '\0';

// Valida acesso por senha usando o teclado matricial
void validarAcessoSenhaTeclado() {
  char tecla = teclado.obterTecla();
  if (tecla != '\0') {  //checagem se nenhuma tecla está sendo pressionada
    if (tecla && tecla != 'C') {
      if (tecla == '#') {
        if (senhaAtual == "1234") {
          googleSheets.enviarDados("Senha", senhaAtual);
          conexao.enviarAcessoMQTT(senhaAtual, "Senha");
          liberarAcesso();
          senhaAtual = "";
        } else {
          Serial.println("Senha incorreta.");
          lcd.clear();
          lcd.print("Senha incorreta");
          senhaAtual = "";
          lastInteractionTime = millis();
        }
      } else if (tecla == '*') {
        if (senhaAtual.length() > 0) {
          senhaAtual.remove(senhaAtual.length() - 1);
          lcd.clear();
          lcd.print("Senha: ");
          lcd.print(String(senhaAtual.length(), '*'));
        }
      } else if (tecla == 'D') {  // Verificação para o botão 'D'
        Serial.println("Operação cancelada. Retornando ao menu...");
        senhaAtual = "";
        lastInteractionTime = millis();
        lcd.clear();            // Limpa a tela ao retornar ao menu
        lcd.mensagemInicial();  // Retorna ao menu inicial
        return;                 // Retorna para o menu sem realizar mais ações
      } else {
        senhaAtual += tecla;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Senha: ");
        lcd.setCursor(0, 1);
        for (int i = 0; i < senhaAtual.length(); i++) {
          lcd.print("*");
        }
      }
      lastInteractionTime = millis();
      wait(300);
    }
  }
}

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
        lastInteractionTime = millis();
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
  lastInteractionTime = millis();
}

// Cria um objeto button da classe ControllButton para ativar a função escolherFormaDeAcesso
ControllButton button(BOTAO_PIN, escolherFormaDeAcesso);

// função que permite o cadastro de um novo cartão
void cadastrarRFID() {
  lcd.clear();
  lcd.print("Cadastro RFID:");
  String uid = rfid.lerUID();
  if (uid != "" && rfid.cadastrarCartao()) {
    rfid.cadastrarCartao();
    Serial.println("Cartão RFID cadastrado com sucesso.");
    lcd.clear();
    lcd.print("RFID cadastrado");
    lastInteractionTime = millis();
  } else {
    Serial.println("Falha no cadastro do cartão.");
    lcd.clear();
    lcd.print("Erro no cadastro!");
    lastInteractionTime = millis();
  }
}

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
  buzzer.ligarBuzzer();
  tempoBuzzer = millis();
  tempoDestrancado = millis();
  Serial.println("Acesso concedido.");
  lcd.clear();
  lcd.print("Acesso concedido!");
  lastInteractionTime = millis();
}

// Função executada quando o acesso é negado
void negarAcesso() {
  ledVermelho.ligarLED();
  tempoLEDVermelho = millis();
  buzzer.ligarBuzzer();
  wait(300);
  buzzer.desligarBuzzer();
  wait(300);
  buzzer.ligarBuzzer();
  tempoBuzzer = millis();
}

// Função que verifica as digitais lidas
void validarAcessoDigital() {
  int idBiometria = biometria.verificarDigital();
  if (idBiometria != -1) {
    Serial.println("Acesso concedido por digital.");
    googleSheets.enviarDados("Biometria", String(idBiometria));
    conexao.enviarAcessoMQTT(String(idBiometria), "Biometria");
    liberarAcesso();
  }
}

// Função que verifica os cartões lidos
void validarAcessoRFID() {
  String uid = rfid.lerUID();
  if (uid != "") {
    String uidsExistentes = rfid.lerTodosCartoesCadastrados();

    // Adiciona um ; no final para garantir correspondência precisa
    String uidComSeparador = uid + ";";

    if (uidsExistentes.indexOf(uidComSeparador) != -1) {
      Serial.println("Cartão reconhecido com UID: " + uid);
      googleSheets.enviarDados("RFID", uid);
      conexao.enviarAcessoMQTT(uid, "RFID");
      liberarAcesso();
    } else {
      Serial.println("Cartão não reconhecido.");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Cartao nao ");
      lcd.setCursor(0, 1);
      lcd.print("reconhecido.");
      lastInteractionTime = millis();
    }
  }
}

// Função que permite o uso de senha
void validarAcessoSenha() {
  if (Serial.available()) {
    String comando = lerSerial();
    if (comando == "#") {
      if (senhaAtual == "1234") {
        googleSheets.enviarDados("Senha", "1234");
        conexao.enviarAcessoMQTT(senhaAtual, "Senha");
        liberarAcesso();
        senhaAtual = "";
      } else {
        Serial.println("Senha incorreta.");
        lcd.clear();
        lcd.print("Senha incorreta");
        senhaAtual = "";
        lastInteractionTime = millis();
      }
    } else if (comando == "*") {
      if (senhaAtual.length() > 0) {
        senhaAtual.remove(senhaAtual.length() - 1);
        lcd.clear();
        lcd.print("Senha: ");
        lcd.print(String(senhaAtual.length(), '*'));
      }
    } else if (comando == "X") {
      Serial.println("Operação cancelada. Retornando ao menu...");
      senhaAtual = "";
      lastInteractionTime = millis();
      return;
    } else {
      senhaAtual += comando;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Senha: ");
      lcd.setCursor(0, 1);
      for (int i = 0; i < senhaAtual.length(); i++) {
        lcd.print("*");
      }
    }
    lastInteractionTime = millis();
    wait(300);
  }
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

// Função que checa se o valor lido LDR está abaixo do valor mínimo
bool ldrCheck() {
  int minimumLight = 1000;
  if (analogRead(LDR_PIN) < minimumLight) {
    return true;
  }
  return false;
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
  conexao.reconectar();

  lcd.atualizarDisplay(lastInteractionTime);
  if (ldrCheck()) {
    rele.atualizar(tempoDestrancado);
  }
  buzzer.atualizarBuzzer(tempoBuzzer);
  button.checkButton();
  ledVerde.atualizarLED(tempoDestrancado);
  ledVermelho.atualizarLED(tempoLEDVermelho);

  validarAcessoDigital();
  validarAcessoRFID();
  validarAcessoSenhaTeclado();
}