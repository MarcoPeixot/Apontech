#include <ArduinoJson.h>
#include <ArduinoJson.hpp>
#include <Arduino_JSON.h>
#include <WiFi.h>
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
const char* ssid = "Sophia's Galaxy";
const char* password = "sophia05";
GoogleSheets googleSheets("https://script.google.com/macros/s/AKfycbwaUauLawZlvHnaYk1yeUHD2BqgWP513CjSMEu1EWqlsCwnAdDqepMA5qxlwTFJRlhQTA/exec");

// MQTT Broker
const char *mqtt_broker = "test.mosquitto.org";
const char *topic = "apontech/entradas";
const int mqtt_port = 1883;
WiFiClient espClient;
PubSubClient client(espClient);

// Definições de pinos
const int PINO_RELE = 2;
const int SS_PIN = 5;   // Pino SS do RFID
const int RST_PIN = 4;  // Pino RST do RFID
const int BOTAO_PIN = 15;
const int PINO_RX_BIOMETRIA = 16;
const int PINO_TX_BIOMETRIA = 17;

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
Biometria biometria(Serial2, PINO_RELE, &lcd);
Teclado teclado(pinosLinhas, pinosColunas, teclas);
String modoAcesso;
String senhaAtual = "";
bool cadastroEmAndamento = false;

static unsigned long lastInteractionTime;
static unsigned long tempoDestrancado;
static unsigned long tempoAtual;
char tecla;

void conectarWiFi() {
    Serial.begin(115200);
    Serial.println("Conectando ao Wi-Fi...");
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print("Wifi não conectado.");
    }
    Serial.println("\nWi-Fi Conectado!");
}

void wait (int tempoDelay){
    lastInteractionTime = millis();
    tempoAtual = millis();
    while (tempoAtual - lastInteractionTime < tempoDelay){
        tempoAtual = millis();
    }
}

// Função para exibir o menu principal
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

void validarAcessoDigital() {
    int digitalLida = biometria.verificarDigital();
    if (digitalLida != -1){
      int idBiometria = biometria.verificarDigital();
      if (idBiometria != -1) {
          googleSheets.enviarDados("Biometria", String(idBiometria));
          enviarDadosMQTT(String(idBiometria), "Biometria");
          rele.destrancar();
          tempoDestrancado = millis();
          Serial.println("Acesso concedido por digital.");
          lcd.clear();
          lcd.print("Acesso concedido!");
          lastInteractionTime = millis();
      } else {
          lcd.clear();
          lcd.print("Digital nao reconhecida.");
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
            rele.destrancar();
            tempoDestrancado = millis();
            Serial.println("Acesso concedido por RFID.");
            lcd.clear();
            lcd.print("Acesso concedido!");
            lastInteractionTime = millis();
        } else {
            Serial.println("Cartão não reconhecido.");
            lcd.clear();
            lcd.print("Cartão não reconhecido.");
            lastInteractionTime = millis();
        }
    } else {
        Serial.println("Nenhum cartão detectado.");
    }

}


void validarAcessoSenha() {
    tecla = teclado.obterTecla();
    if (tecla && tecla != 'C') {
        lcd.print("Senha");
        if (tecla == '#') {
            if (senhaAtual == "1234") {
                googleSheets.enviarDados("Senha", "1234");
                rele.destrancar();
                tempoDestrancado = millis();
                Serial.println("Acesso concedido por senha.");
                lcd.clear();
                lcd.print("Acesso concedido!");
                senhaAtual = "";
                lastInteractionTime = millis();
                enviarDadosMQTT(senhaAtual, "Senha");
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
            lcd.print(String(senhaAtual.length(), '*'));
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
    // Create a JSON document 
    StaticJsonDocument<200> doc;
    
    // Create a nested object
    JsonObject data = doc.createNestedObject("data");
    data["id"] = id;
    data["Tipo de Acesso"] = tipoDeAcesso;
    
    // Serialize JSON to a string
    String jsonString;
    serializeJson(doc, jsonString);
    
    // Print the JSON string
    Serial.println(jsonString);

    // Convert String to const char* and publish the JSON string on the MQTT topic
    client.publish(topic, jsonString.c_str());
}

void setup() {
    // inicialização do monitor serial
    Serial.begin(115200);
    Serial2.begin(57600, SERIAL_8N1, PINO_RX_BIOMETRIA, PINO_TX_BIOMETRIA);
    SPI.begin();
    rfid.RFIDBegin();
    rfid.initEEPROM(512);
    biometria.inicializar();

    // Inicializar o Wi-Fi
    conectarWiFi();

    // Conectar com MQTT
    client.setServer(mqtt_broker, mqtt_port);
    while (!client.connected()) {
        String client_id = "esp32-client-";
        client_id += String(WiFi.macAddress());
        Serial.printf("Cliente %s conectado ao public MQTT broker\n", client_id.c_str());

        if (client.connect(client_id.c_str())) {
            Serial.println("Conectado ao Public EMQX MQTT broker");
            client.publish(topic, "ESP32 conectado");
            client.subscribe(topic);
        } else {
            Serial.print("Falha: ");
            Serial.print(client.state());
            wait(5000);
        }
    }

    // inicializar o LCD
    lcd.LCDBegin();
    lcd.clear();
    lcd.mensagemInicial();

}

void loop() {
    tecla = teclado.obterTecla();
    lcd.atualizarDisplay(lastInteractionTime);
    rele.atualizar(tempoDestrancado);
    validarAcessoDigital();
    validarAcessoRFID();
    validarAcessoSenha();
    cadastrar();
}