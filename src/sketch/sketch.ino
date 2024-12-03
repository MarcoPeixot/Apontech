#include <ArduinoJson.h>
#include <ArduinoJson.hpp>
#include <Arduino_JSON.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "GoogleSheets.h"
#include "rfid.h"
#include "biometria.h"
#include "teclado.h"
#include "lcd.h"
#include "ControlLEDs.h"
#include "rele.h"
#include <SPI.h>
#include <PubSubClient.h>
#include <string>

// Configurações de Wi-Fi e URL do Google Sheets
const char* ssid = "Gustavo Hotspot";
const char* password = "2532767652";
GoogleSheets googleSheets("https://script.google.com/macros/s/AKfycbwaUauLawZlvHnaYk1yeUHD2BqgWP513CjSMEu1EWqlsCwnAdDqepMA5qxlwTFJRlhQTA/exec");

// MQTT Broker
const char *mqtt_broker = "df20b0bfe2984e64aaad6d8fd371b0f8.s1.eu.hivemq.cloud";
const char *mqtt_username = "GustavoBrabo";
const char *mqtt_password = "Astalavista123";
const char *topic = "apontech/entradas";
const char *output_topic = "apontech/saidas";
const int mqtt_port = 8883;
// Para conectar, vá no websocket HiveMQ e coloque o host, username, senha, porta 8884, e inscreva-se no tópico

WiFiClientSecure espClient;
PubSubClient client(espClient);

// Definições de pinos
const int PINO_RELE = 2;
const int SS_PIN = 5;   // Pino SS do RFID
const int RST_PIN = 4;  // Pino RST do RFID
const int BOTAO_PIN = 15;
const int PINO_RX_BIOMETRIA = 16;
const int PINO_TX_BIOMETRIA = 17;
const int LED_PIN = 15;

// Configuração do teclado matricial
byte pinosLinhas[4] = {12, 13, 14, 27};
byte pinosColunas[4] = {25, 26, 32, 33};
char teclas[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

// Instâncias de componentes usando as bibliotecas
LCD lcd;
Rele rele(PINO_RELE, &lcd);
RFID rfid(SS_PIN, RST_PIN, BOTAO_PIN, &rele);
ControlLEDs led(LED_PIN);
Biometria biometria(Serial2, PINO_RELE, &lcd);
Teclado teclado(pinosLinhas, pinosColunas, teclas);
String modoAcesso;
String senhaAtual = "";
bool cadastroEmAndamento = false;
bool offlineMode = 0;

// Declaração de varíaveis para controle de componentes
static unsigned long lastInteractionTime;
static unsigned long tempoDestrancado;
static unsigned long tempoAtual;
unsigned long retryMillis = 0; // guarda última tentativa de conexão com WiFi ou MQTT
const int intervalRetry = 10000; // tempo de intervalo entre tentativas de reconexão 
const int intervalOffline = 10000; // tempo de intervalo entre tentativas de reconexão modo offline
unsigned long retryCount = 0; // conta tentativas de reconexão
const int retryMax = 20; // quantidade de tentativas até ativar modo offline
char tecla;

void conectarWiFi() {
    Serial.println("Conectando ao Wi-Fi...");
    WiFi.begin(ssid, password);
    WiFi.disconnect();
    WiFi.reconnect();
    if(WiFi.status() != WL_CONNECTED){
      ++retryCount;
    }
}

void conectarMQTT(PubSubClient &client, const char* topic) {
    if (!client.connected()) {
        String client_id = "apontech-client-";
        client_id += String(WiFi.macAddress()); // Cria id único usando endereço MAC
        Serial.printf("Attempting to connect as %s to the MQTT broker...\n", client_id.c_str());
        if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
            Serial.println("Connected to MQTT broker.");
            client.publish(output_topic, "Dispositivo Apontech conectado!");
            client.subscribe(topic);
            Serial.println("Successfully subscribed to the topic.");
            offlineMode = 0;
        } else {
            Serial.println("Failed to connect to MQTT broker.");
            ++retryCount;
        }
    }
}

void wait (int tempoDelay){
    unsigned long tempoInicial = millis();
    tempoAtual = millis();
    while (tempoAtual - tempoInicial < tempoDelay){
        tempoAtual = millis();
    }
}

// Função para exibir o menu
void exibirMenu() {
    lcd.clear();
    lcd.print("Escolha modo:");
    lcd.setCursor(0, 1);
    lcd.print("A=Digital B=RFID");
    lcd.setCursor(0, 2);
    lcd.print("C=Senha D=Voltar");
    modoAcesso = ""; // Reseta o modo de acesso ao exibir o menu
}

void escolherFormaDeAcesso() {
    exibirMenu();
    bool escolhaFeita = false;
    while (!escolhaFeita) {
        char escolha = teclado.obterTecla();
        if (escolha == 'A' || escolha == 'B' || escolha == 'C') {
            modoAcesso = String(escolha);
            Serial.print("Modo de acesso escolhido: ");
            Serial.println(modoAcesso);
            lcd.clear();
            lcd.print("Modo: ");
            lcd.print(modoAcesso);
            escolhaFeita = true;
            wait(2000);
            iniciarCadastro();
            
        } else if (escolha == 'D') {
            Serial.println("Operação cancelada. Retornando ao menu...");
            return; // Volta ao menu principal
        }
    }
}

int obterIdDoTeclado() {
    String idStr = "";
    lcd.clear();
    lcd.print("Digite o ID:");

    while (true) {
        tecla = teclado.obterTecla();
        if (tecla) {
            if (tecla == '#') {
                int id = idStr.toInt();
                if (id > 0 && id <= 240) {
                    return id;
                } else {
                    lcd.clear();
                    lcd.print("ID invalido!");
                    wait(2000);
                    lcd.clear();
                    lcd.print("Digite o ID:");
                    idStr = "";
                }
            } else if (tecla == '*') {
                if (idStr.length() > 0) {
                    idStr.remove(idStr.length() - 1);
                    lcd.clear();
                    lcd.print("ID: ");
                    lcd.print(idStr);
                }
            } else if (tecla == 'D') {
                lcd.clear();
                Serial.println("Cadastro cancelado. Retornando ao menu...");
                //escolherFormaDeAcesso();
                return -1;
            } else if (isDigit(tecla)) {
                idStr += tecla;
                lcd.clear();
                lcd.print("ID: ");
                lcd.print(idStr);
            }
        }
    }
}

void iniciarCadastro() {
    int id = obterIdDoTeclado();
    if (id == -1) return;

    if (modoAcesso == "A") {
        lcd.clear();
        lcd.print("Cadastro Digital:");
        if (biometria.cadastrarDigital(id)) {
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
    } else if (modoAcesso == "B") {
        lcd.clear();
        lcd.print("Cadastro RFID:");
        String uid = rfid.lerUID(); // Tente ler o UID do cartão
        rfid.cadastrarCartao(uid);
        if (uid != "" && rfid.cadastrarCartao(uid)) {
            Serial.println("Cartão RFID cadastrado com sucesso.");
            lcd.clear();
            lcd.print("RFID cadastrado");
            wait(2000);
        } else {
            Serial.println("Falha no cadastro do cartão.");
            lcd.clear();
            lcd.print("Erro no cadastro!");
            wait(2000);
        }
    }
    cadastroEmAndamento = false;
}

void cadastrarRFID(){
    cadastroEmAndamento = true;
    lcd.clear();
    lcd.print("Cadastro RFID:");
    String uid = rfid.lerUID(); // Tente ler o UID do cartão
    rfid.cadastrarCartao(uid);
    if (uid != "" && rfid.cadastrarCartao(uid)) {
        Serial.println("Cartão RFID cadastrado com sucesso.");
        lcd.clear();
        lcd.print("RFID cadastrado");
        wait(2000);
    } else {
        Serial.println("Falha no cadastro do cartão.");
        lcd.clear();
        lcd.print("Erro no cadastro!");
        wait(2000);
    }
    cadastroEmAndamento = false;
}

void liberarAcesso(){
  rele.destrancar();
  led.ligarLED();
  tempoDestrancado = millis();
  Serial.println("Acesso concedido.");
  lcd.clear();
  lcd.print("Acesso concedido!");
  lastInteractionTime = millis();
}

void validarAcessoDigital() {
    int digitalLida = biometria.verificarDigital();
    if (digitalLida != -1){
      int idBiometria = biometria.verificarDigitalCadastrada();
      if (idBiometria != -1) {
          googleSheets.enviarDados("Biometria", String(idBiometria));
          enviarDadosMQTT(String(idBiometria), "Biometria");
          liberarAcesso();
      } else {
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Digital nao");
          lcd.setCursor(0, 1);
          lcd.print("reconhecida.");
          lastInteractionTime = millis();
      }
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
            enviarDadosMQTT(uid, "RFID");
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
    tecla = teclado.obterTecla();
    if (tecla && tecla != 'C') {
        if (tecla == '#') {
            if (senhaAtual == "1234") {
                googleSheets.enviarDados("Senha", "1234");
                enviarDadosMQTT(senhaAtual, "Senha");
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
            for (int i = 0; i < senhaAtual.length(); i++){
              lcd.print("*");
            }
        }
        lastInteractionTime = millis();
    }
}

void cadastrar(){
    if (tecla == 'C'){
        escolherFormaDeAcesso();
    }
}

void enviarDadosMQTT (String id, String tipoDeAcesso){
    StaticJsonDocument<200> doc;
    JsonObject data = doc.createNestedObject("data");
    data["id"] = id;
    data["tipoDeAcesso"] = tipoDeAcesso;
    String jsonString;
    serializeJson(doc, jsonString);
    Serial.println(jsonString);
    if (client.connected()){
      client.publish(output_topic, jsonString.c_str());
      Serial.println("Mensagem enviada!");
    } else {
      Serial.println("MQTT não conectado, mensagem não enviada.");
      }
}

void setup() {
    // inicialização do monitor serial
    Serial.begin(115200);
    Serial2.begin(57600, SERIAL_8N1, PINO_RX_BIOMETRIA, PINO_TX_BIOMETRIA);
    SPI.begin();
    rfid.RFIDBegin();
    rfid.initEEPROM(512);
    led.begin();
    biometria.inicializar();

    // Inicializar o Wi-Fi
    conectarWiFi();
    client.setServer(mqtt_broker, mqtt_port);
    espClient.setInsecure();

    // inicializar o LCD
    lcd.LCDBegin();
    lcd.clear();
    lcd.mensagemInicial();

}

void loop() {
  if ( !offlineMode && millis() - retryMillis >= intervalRetry || millis() - retryMillis >= intervalOffline) {
    if (WiFi.status() != WL_CONNECTED) {
        retryMillis = millis();
        Serial.println("Wi-Fi lost. Reconnecting...");
        conectarWiFi();
    };
    if (!client.connected()) {
        retryMillis = millis();
        conectarMQTT(client, topic);
    } else {
      retryCount = 0;
      retryMillis = millis();
    };
  };
  if (retryCount >= retryMax){
    offlineMode = 1;
  }
    if (client.connected()){
      client.loop(); // Mantém a conexão MQTT
    };
    tecla = teclado.obterTecla();
    lcd.atualizarDisplay(lastInteractionTime);
    rele.atualizar(tempoDestrancado);
    led.atualizarLED(tempoDestrancado);
    validarAcessoDigital();
    validarAcessoRFID();
    validarAcessoSenha();
    cadastrar();
}