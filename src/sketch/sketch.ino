#include <ArduinoJson.h>
#include <ArduinoJson.hpp>
#include <Arduino_JSON.h>
#include <WiFi.h>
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

// Configurações de Wi-Fi
const char* ssid = "Sophia's Galaxy";           // Nome da rede Wi-Fi
const char* password = "sophia05";              // Senha da rede Wi-Fi

// Instância da API do Google Sheets
GoogleSheets googleSheets("<URL Google Sheets>"); // URL do script do Google Sheets

// MQTT Broker
const char *mqtt_broker = "test.mosquitto.org";
const char *topic = "apontech";
const int mqtt_port = 1883;
WiFiClient espClient;
PubSubClient client(espClient);

// Definições de pinos
const int PINO_RELE = 2;                        // Pino de controle do relé
const int SS_PIN = 5;                           // Pino SS do módulo RFID
const int RST_PIN = 4;                          // Pino RST do módulo RFID
const int BOTAO_PIN = 15;                       // Pino do botão para interação
const int PINO_RX_BIOMETRIA = 16;               // Pino RX do sensor biométrico
const int PINO_TX_BIOMETRIA = 17;               // Pino TX do sensor biométrico

// Configuração do teclado matricial
byte pinosLinhas[4] = {12, 13, 14, 27};         // Pinos conectados às linhas do teclado
byte pinosColunas[4] = {25, 26, 32, 33};        // Pinos conectados às colunas do teclado
char teclas[4][4] = {                           // Mapeamento das teclas do teclado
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

// Declaração de varíaveis para controle de componentes
static unsigned long lastInteractionTime;
static unsigned long tempoDestrancado;
static unsigned long tempoAtual;
char tecla;

void conectarWiFi() {
    Serial.begin(115200);                       // Inicializa a comunicação serial
    Serial.println("Conectando ao Wi-Fi...");
    WiFi.begin(ssid, password);                 // Conecta à rede Wi-Fi
    while (WiFi.status() != WL_CONNECTED) {     // Aguarda a conexão ser estabelecida
        Serial.print(".");                      // Exibe "." no console até conectar
    }
    Serial.println("\nWi-Fi Conectado!");
}

// Função de delay personalizada
void wait(int tempoDelay) {
    lastInteractionTime = millis();             // Marca o início do delay
    tempoAtual = millis();
    while (tempoAtual - lastInteractionTime < tempoDelay) {
        tempoAtual = millis();                  // Aguarda o tempo passar
    }
}

// Função para exibir o menu no LCD
void exibirMenu() {
    lcd.clear();
    lcd.print("Escolha modo:");
    lcd.setCursor(0, 1);
    lcd.print("A=Digital B=RFID");
    lcd.setCursor(0, 2);
    lcd.print("C=Senha D=Voltar");
    modoAcesso = "";                            // Reseta o modo de acesso ao exibir o menu
}

void cadastrarRFID(){
    lcd.clear();
    lcd.print("Cadastro RFID:"); // Mensagem de cadastro no LCD
    String uid = rfid.lerUID(); // Lê o UID do cartão
    rfid.cadastrarCartao(uid); // Cadastra o UID
    if (uid != "" && rfid.cadastrarCartao(uid)) { // Verifica se o cadastro foi bem-sucedido
        Serial.println("Cartão RFID cadastrado com sucesso."); // Confirmação no monitor serial
        lcd.clear();
        lcd.print("RFID cadastrado"); // Confirmação no LCD
        wait(2000);
    } else {
        Serial.println("Falha no cadastro do cartão."); // Erro no monitor serial
        lcd.clear();
        lcd.print("Erro no cadastro!"); // Erro no LCD
        wait(2000);
    }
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
    int idBiometria = biometria.verificarDigital();
    if (idBiometria != -1) {
        googleSheets.enviarDados("Biometria", String(idBiometria));
        rele.destrancar();
        Serial.println("Acesso concedido por digital.");
        tempoDestrancado = millis();
    }
    lastInteractionTime = millis();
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
            Serial.println("Cartão não reconhecido."); // Mensagem de erro no monitor serial
            lcd.clear();
            lcd.print("Cartão não reconhecido."); // Mensagem de erro no LCD
            lastInteractionTime = millis();
        }
    } else {
        Serial.println("Nenhum cartão detectado."); // Mensagem de erro no monitor serial
    }
}



void validarAcessoSenha() {
    tecla = teclado.obterTecla();
    if (tecla && tecla != 'C') {
        if (tecla == '#') {
            if (senhaAtual == "1234") {
                googleSheets.enviarDados("Senha", "1234");
                enviarAcessoMQTT(senhaAtual, "Senha");
                liberarAcesso();
                senhaAtual = "";
            } else {
                Serial.println("Senha incorreta."); // Mensagem de erro no monitor serial
                lcd.clear();
                lcd.print("Senha incorreta"); // Mensagem de erro no LCD
                senhaAtual = ""; // Reseta a senha digitada
                lastInteractionTime = millis();
            }
        } else if (tecla == '*') { // Remove o último caractere com '*'
            if (senhaAtual.length() > 0) {
                senhaAtual.remove(senhaAtual.length() - 1);
                lcd.clear();
                lcd.print("Senha: ");
                lcd.print(String(senhaAtual.length(), '*')); // Exibe a senha parcial
            }
        } else if (tecla == 'D') { // Cancela a operação com 'D'
            Serial.println("Operação cancelada. Retornando ao menu...");
            senhaAtual = ""; // Reseta a senha digitada
            lastInteractionTime = millis();
            return;
        } else {
            senhaAtual += tecla; // Adiciona a tecla à senha
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Senha: ");
            lcd.setCursor(0, 1);
            lcd.print(String(senhaAtual.length(), '*')); // Exibe a senha com máscara
        }
        lastInteractionTime = millis(); // Atualiza o tempo de interação
    }
}

// Callback para quando uma mensagem é recebida
void callback(char* topic, byte* message, unsigned int length) {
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
    } else if (messageTemp == "Cadastro RFID") {
        lcd.clear();
        lcd.print("Cadastro RFID:");
        String uid = rfid.lerUID(); // Tente ler o UID do cartão
        if (uid != "" && rfid.cadastrarCartao(uid)) {
            rfid.cadastrarCartao(uid);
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
}

void enviarAcessoMQTT (String id, String tipoDeAcesso){
    StaticJsonDocument<200> doc;
    JsonObject data = doc.createNestedObject("data");
    data["id"] = id;
    data["Tipo de Acesso"] = tipoDeAcesso;
    String jsonString;
    serializeJson(doc, jsonString);
    Serial.println(jsonString);
    client.publish(topic, jsonString.c_str());
}

void setup() {
    // Inicializa a comunicação serial para depuração
    Serial.begin(115200);

    // Configura a comunicação serial do sensor biométrico com pinos RX e TX
    Serial2.begin(57600, SERIAL_8N1, PINO_RX_BIOMETRIA, PINO_TX_BIOMETRIA);

    // Inicializa a comunicação SPI, usada pelo módulo RFID
    SPI.begin();

    // Configura o módulo RFID e inicializa a memória EEPROM
    rfid.RFIDBegin();
    rfid.initEEPROM(512);

    // Inicializa o sensor biométrico
    biometria.inicializar();

    // Conecta à rede Wi-Fi configurada
    conectarWiFi();

    // Configura o broker MQTT para envio e recebimento de mensagens
    client.setServer(mqtt_broker, mqtt_port);
    while (!client.connected()) {
        String client_id = "esp32-client-";
        client_id += String(WiFi.macAddress()); // Define um ID único para o cliente MQTT
        Serial.printf("Cliente %s conectado ao public MQTT broker\n", client_id.c_str());

        if (client.connect(client_id.c_str())) {
            Serial.println("Conectado ao Public EMQX MQTT broker");
            client.publish(topic, "ESP32 conectado"); // Envia mensagem inicial de conexão
            client.subscribe(topic); // Subscreve ao tópico MQTT configurado
        } else {
            Serial.print("Falha: ");
            Serial.print(client.state()); // Exibe o estado do cliente MQTT no console
            wait(5000); // Aguarda antes de tentar reconectar
        }
    }

    // Inicializa o display LCD
    lcd.LCDBegin();
    lcd.clear();
    lcd.mensagemInicial();

    client.setCallback(callback);

}

void loop() {
    client.loop();
    tecla = teclado.obterTecla();

    // Atualiza o display LCD com base na última interação do usuário
    lcd.atualizarDisplay(lastInteractionTime);

    // Atualiza o estado do relé (trava elétrica) com base no tempo de destrancamento
    rele.atualizar(tempoDestrancado);

    // Valida o acesso por digital
    validarAcessoDigital();

    // Valida o acesso por RFID
    validarAcessoRFID();

    // Valida o acesso por senha
    validarAcessoSenha();
}