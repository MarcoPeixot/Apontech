#include <ArduinoJson.h>
#include <ArduinoJson.hpp>
#include <Arduino_JSON.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "GoogleSheets.h"
#include "rfid.h"
#include "biometria.h"
#include <Adafruit_Fingerprint.h>
#include "teclado.h"
#include "lcd.h"
#include "ControlLEDs.h"
#include "rele.h"
#include <SPI.h>
#include <PubSubClient.h>
#include <string>
#include "controllButton.h"
#include "buzzer.h"

// Configurações de Wi-Fi e URL do Google Sheets
const char *ssid = "Sophia's Galaxy";
const char *password = "sophia05";
GoogleSheets googleSheets("https://script.google.com/macros/s/AKfycbwaUauLawZlvHnaYk1yeUHD2BqgWP513CjSMEu1EWqlsCwnAdDqepMA5qxlwTFJRlhQTA/exec");

// MQTT Broker
// const char *mqtt_broker = "wss://36d9e00a808c47b8b761d63a78047315.s1.eu.hivemq.cloud:8884/mqtt";
// const char *mqtt_username = "GustavoBrabo";
// const char *mqtt_password = "Astalavista123";
// const char *topico = "apontech";
// const char *topico_cadastro = "apontech/cadastro";
// const char *topico_acessos = "apontech/dados";
// const int mqtt_port = 8883;
// WiFiClientSecure espClient;
// PubSubClient client(espClient);

// MQTT Broker
const char *mqtt_broker = "test.mosquitto.org";
const char *topic = "apontech";
const int mqtt_port = 1883;
WiFiClient espClient;
PubSubClient client(espClient);

// Definições de pinos
const int PINO_RELE = 2;
const int SS_PIN = 5;   // Pino SS do RFID
const int RST_PIN = 4;  // Pino RST do RFID
const int BOTAO_PIN = 35;
const int PINO_RX_BIOMETRIA = 16;
const int PINO_TX_BIOMETRIA = 17;
const int LED_VERDE = 25;
const int LED_VERMELHO = 32;
const int LDR_PIN = 33;
const int BUZZER_PIN = 27;

// Instâncias de componentes usando as bibliotecas
LCD lcd;
Teclado teclado;
Rele rele(PINO_RELE, &lcd);
RFID rfid(SS_PIN, RST_PIN, BOTAO_PIN, &rele, &lcd);
Buzzer buzzer(BUZZER_PIN);
ControlLEDs ledVerde(LED_VERDE);
ControlLEDs ledVermelho(LED_VERMELHO);
Biometria biometria(Serial2, PINO_RELE, &lcd, &ledVermelho);

// Declaração de varíaveis para controle de componentes
static unsigned long lastInteractionTime;
static unsigned long tempoDestrancado;
static unsigned long tempoAtual;
static unsigned long tempoLEDVermelho;
static unsigned long tempoBuzzer;
unsigned long retryMillis = 0;      // guarda última tentativa de conexão com WiFi ou MQTT
const int intervalRetry = 10000;    // tempo de intervalo entre tentativas de reconexão
const int intervalOffline = 10000;  // tempo de intervalo entre tentativas de reconexão modo offline
unsigned long retryCount = 0;       // conta tentativas de reconexão
const int retryMax = 20;            // quantidade de tentativas até ativar modo offline
char tecla;
String modoAcesso;
String senhaAtual = "";
bool offlineMode = 0;

void conectarWiFi() {
  Serial.println("Conectando ao Wi-Fi...");
  WiFi.begin(ssid, password);
  WiFi.disconnect();
  WiFi.reconnect();
  if (WiFi.status() != WL_CONNECTED) {
    ++retryCount;
  }
}

// void conectarMQTT(PubSubClient &client, const char *topic) {
//   if (!client.connected()) {
//     String client_id = "apontech-client-";
//     client_id += String(WiFi.macAddress());  // Cria id único usando endereço MAC
//     Serial.printf("Tentando conectar as %s ao MQTT broker...\n", client_id.c_str());
//     if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
//       Serial.println("Connectado ao MQTT broker.");
//       client.publish(topico, "Dispositivo Apontech conectado!");
//       client.subscribe(topico);
//       Serial.println("Subscrito ao tópico.");
//       offlineMode = 0;
//     } else {
//       Serial.println("Falha ao conectar ao MQTT broker.");
//       ++retryCount;
//     }
//   }
// }

void wait(int tempoDelay) {
  unsigned long tempoInicial = millis();
  tempoAtual = millis();
  while (tempoAtual - tempoInicial < tempoDelay) {
    tempoAtual = millis();
  }
}

// Função para exibir o menu
void exibirMenu() {
  lcd.clear();
  lcd.print("Escolha modo:");
  lcd.setCursor(0, 1);
  lcd.print("A=Digital B=RFID");
  modoAcesso = "";  // Reseta o modo de acesso ao exibir o menu
  lastInteractionTime = millis();
}

void escolherFormaDeAcesso() {
    exibirMenu();
    bool escolhaFeita = false;
    while (!escolhaFeita) {
        char escolha = teclado.obterTecla();
        if (escolha == 'A') {
            lcd.clear();
            lcd.print("Modo: ");
            lcd.print("Digital"); 
            wait(1000);
            cadastrarDigital();   
            escolhaFeita = true;   
        } else if (escolha == 'B') {
            lcd.clear();
            lcd.print("Modo: ");
            lcd.print("RFID"); 
            wait(1000);
            rfid.cadastrarCartao(); 
            lastInteractionTime = millis();  
            escolhaFeita = true;   
        } else if (escolha == 'D') {
            Serial.println("Operação cancelada. Retornando ao menu...");
            return; // Volta ao menu principal
        }
    }
}

// Cria o botão que ativa o menu
ControllButton button(BOTAO_PIN, escolherFormaDeAcesso);

void cadastrarRFID() {
    lcd.clear();
    lcd.print("Cadastro RFID:");
    String uid = rfid.lerUID();  // Tente ler o UID do cartão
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

void cadastrarDigital(){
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

void negarAcesso(){
  ledVermelho.ligarLED();
  tempoLEDVermelho = millis();
  buzzer.ligarBuzzer();
  wait(300);
  buzzer.desligarBuzzer();
  wait(300);
  buzzer.ligarBuzzer();
  tempoBuzzer = millis();
}

void validarAcessoDigital() {
  int idBiometria = biometria.verificarDigital();
  if (idBiometria != -1) {
    Serial.println("Acesso concedido por digital.");
    googleSheets.enviarDados("Biometria", String(idBiometria));
    enviarAcessoMQTT(String(idBiometria), "Biometria");
    liberarAcesso();
  }
}

void validarAcessoRFID() {
  String uid = rfid.lerUID();
  if (uid != "") {
    String uidExistente = rfid.lerCartaoCadastrado();

    // Verifica se o UID está cadastrado
    if (uidExistente == uid) {
      Serial.println("Cartão reconhecido com UID: " + uid);
      googleSheets.enviarDados("RFID", uid);
      enviarAcessoMQTT(uid, "RFID");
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

void validarAcessoSenha() {
  char tecla = teclado.obterTecla();
  if (tecla != '/0') { //checagem se nenhuma tecla está sendo pressionada
    if (tecla && tecla != 'C') {
      if (tecla == '#') {
        if (senhaAtual == "1234") {
          googleSheets.enviarDados("Senha", "1234");
          enviarAcessoMQTT(senhaAtual, "Senha");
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
      } else if (tecla == 'D') {
        Serial.println("Operação cancelada. Retornando ao menu...");
        senhaAtual = "";
        lastInteractionTime = millis();
        return;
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


// Callback para quando uma mensagem é recebida
void callback(char *topic, byte *message, unsigned int length) {
  Serial.print("Mensagem recebida no tópico: ");
  Serial.println(topic);

  // Converte a mensagem para String
  String messageTemp;
  for (int i = 0; i < length; i++) {
    messageTemp += (char)message[i];
  }
  Serial.println("Mensagem: " + messageTemp);

  // Verifica se a mensagem é o comando esperado
  if (messageTemp == "Cadastro Biometria") {
    cadastrarDigital();
  } else if (messageTemp == "Cadastro RFID") {
    rfid.cadastrarCartao();
  }
}

void enviarAcessoMQTT(String id, String tipoDeAcesso) {
  StaticJsonDocument<200> doc;
  JsonObject data = doc.createNestedObject("data");
  data["id"] = id;
  data["tipoDeAcesso"] = tipoDeAcesso;
  String jsonString;
  serializeJson(doc, jsonString);
  Serial.println(jsonString);
  if (client.connected()) {
    client.publish(topic, jsonString.c_str());
    Serial.println("Mensagem enviada!");
  } else {
    Serial.println("MQTT não conectado, mensagem não enviada.");
  }
}

// checagem do ldr (se estiver ativado)
bool ldrCheck() {
    int minimumLight = 1000; // luz mínima
    if (analogRead(LDR_PIN) < minimumLight){ // se luz atual menor do que luz mínima
        return true; //indica que a porta está fechada
    }
    return false;
}

void setup() {
  // inicialização do monitor serial
  Serial.begin(115200);
  Serial2.begin(57600, SERIAL_8N1, PINO_RX_BIOMETRIA, PINO_TX_BIOMETRIA);
  SPI.begin();
  rfid.RFIDBegin();
  rfid.initEEPROM();
  ledVerde.begin();
  ledVermelho.begin();
  biometria.inicializar();
  button.beginButton();
  teclado.inicializar();

  // Inicializar o Wi-Fi
  conectarWiFi();
    
    client.setServer(mqtt_broker, mqtt_port);
    // while (!client.connected()) {
    //     String client_id = "esp32-client-";
    //     client_id += String(WiFi.macAddress()); // Define um ID único para o cliente MQTT
    //     Serial.printf("Cliente %s conectado ao public MQTT broker\n", client_id.c_str());

    //     if (client.connect(client_id.c_str())) {
    //         Serial.println("Conectado ao Public EMQX MQTT broker");
    //         client.publish(topic, "ESP32 conectado"); // Envia mensagem inicial de conexão
    //         client.subscribe(topic); // Subscreve ao tópico MQTT configurado
    //     } else {
    //         Serial.print("Falha: ");
    //         Serial.print(client.state()); // Exibe o estado do cliente MQTT no console
    //         wait(5000); // Aguarda antes de tentar reconectar
    //     }
    // }
  //client.setServer(mqtt_broker, mqtt_port);
  //conectarMQTT(client, topic);
  //conectarMQTT(client, topico_cadastro);
  //conectarMQTT(client, topico_acessos);
  //espClient.setInsecure();

  // inicializar o LCD
  lcd.inicializar();
  lcd.clear();
  lcd.mensagemInicial();

  client.setCallback(callback);

  rfid.listarCadastrados();
}

void loop() {

  client.loop();

  // if (!offlineMode && millis() - retryMillis >= intervalRetry || millis() - retryMillis >= intervalOffline) {
  //   if (WiFi.status() != WL_CONNECTED) {
  //     retryMillis = millis();
  //     Serial.println("Wi-Fi lost. Reconnecting...");
  //     conectarWiFi();
  //   };
  //   if (!client.connected()) {
  //     retryMillis = millis();
  //     // conectarMQTT(client, topico);
  //     // conectarMQTT(client, topico_cadastro);
  //     // conectarMQTT(client, topico_acessos);
  //   } else {
  //     retryCount = 0;
  //     retryMillis = millis();
  //   };
  // };
  // if (retryCount >= retryMax) {
  //   offlineMode = 1;
  // }
  // if (client.connected()) {
  //   client.loop();  // Mantém a conexão MQTT
  // };

  //tecla = teclado.obterTecla();
  lcd.atualizarDisplay(lastInteractionTime);
  if (ldrCheck()){
    rele.atualizar(tempoDestrancado);
  }
  buzzer.atualizarBuzzer(tempoBuzzer);
  button.checkButton();
  ledVerde.atualizarLED(tempoDestrancado);
  ledVermelho.atualizarLED(tempoLEDVermelho);
  validarAcessoDigital();
  validarAcessoRFID();
  validarAcessoSenha();
}