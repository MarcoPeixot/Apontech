#include <ArduinoJson.h>           // Biblioteca para manipulação de objetos JSON
#include <ArduinoJson.hpp>         // Complemento da biblioteca ArduinoJson
#include <Arduino_JSON.h>          // Biblioteca alternativa para manipular JSON
#include <WiFi.h>                  // Biblioteca para conexão Wi-Fi
#include "GoogleSheets.h"          // Classe para integração com Google Sheets
#include "rfid.h"                  // Classe para manipulação do módulo RFID
#include "biometria.h"             // Classe para controle do sensor biométrico
#include "teclado.h"               // Classe para controle do teclado matricial
#include "lcd.h"                   // Classe para exibição de mensagens no display LCD
#include "ControlLEDs.h"           // Classe para controle de LEDs
#include "rele.h"                  // Classe para controle do relé
#include <SPI.h>                   // Biblioteca para comunicação SPI
#include <PubSubClient.h>          // Biblioteca para comunicação via MQTT
#include <string>                  // Biblioteca padrão para manipulação de strings

// Configurações de Wi-Fi
const char* ssid = "Sophia's Galaxy";           // Nome da rede Wi-Fi
const char* password = "sophia05";              // Senha da rede Wi-Fi

// Instância da API do Google Sheets
GoogleSheets googleSheets("<URL Google Sheets>"); // URL do script do Google Sheets

// Configurações do broker MQTT
const char *mqtt_broker = "test.mosquitto.org";  // Endereço do broker MQTT
const char *topic = "apontech/entradas";        // Tópico para envio de dados via MQTT
const int mqtt_port = 1883;                     // Porta padrão do MQTT
WiFiClient espClient;                           // Cliente Wi-Fi para comunicação com o broker MQTT
PubSubClient client(espClient);                 // Instância do cliente MQTT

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

// Instâncias dos componentes do sistema
LCD lcd;                                        // Instância do display LCD
Rele rele(PINO_RELE, &lcd);                     // Instância do controle do relé
RFID rfid(SS_PIN, RST_PIN, BOTAO_PIN, &rele);   // Instância do módulo RFID
Biometria biometria(Serial2, PINO_RELE, &lcd);  // Instância do sensor biométrico
Teclado teclado(pinosLinhas, pinosColunas, teclas); // Instância do teclado matricial

// Variáveis globais
String modoAcesso;                              // Modo de acesso atual (digital, RFID, senha)
String senhaAtual = "";                         // Senha digitada pelo usuário
bool cadastroEmAndamento = false;               // Indica se um cadastro está em andamento
static unsigned long lastInteractionTime;       // Armazena o tempo da última interação
static unsigned long tempoDestrancado;          // Tempo em que a porta foi destrancada
static unsigned long tempoAtual;                // Tempo atual para cálculos
char tecla;                                     // Última tecla pressionada no teclado

// Função para conectar ao Wi-Fi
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

// Função para selecionar o modo de acesso
void escolherFormaDeAcesso() {
    exibirMenu();                               // Exibe o menu no LCD
    bool escolhaFeita = false;                  // Indica se o usuário fez uma escolha
    while (!escolhaFeita) {
        char escolha = teclado.obterTecla();    // Lê a tecla pressionada
        if (escolha == 'A' || escolha == 'B' || escolha == 'C') {
            modoAcesso = String(escolha);       // Define o modo de acesso
            Serial.print("Modo escolhido: ");
            Serial.println(modoAcesso);
            lcd.clear();
            lcd.print("Modo: ");
            lcd.print(modoAcesso);
            escolhaFeita = true;                // Finaliza a escolha
            wait(2000);                         // Aguarda antes de prosseguir
            iniciarCadastro();                  // Inicia o cadastro no modo selecionado
        } else if (escolha == 'D') {            // Caso o usuário escolha voltar
            Serial.println("Operação cancelada.");
            return;
        }
    }
}

// Função para capturar o ID digitado pelo teclado
int obterIdDoTeclado() {
    String idStr = "";                          // Armazena o ID digitado
    lcd.clear();
    lcd.print("Digite o ID:");
    while (true) {
        tecla = teclado.obterTecla();
        if (tecla) {
            if (tecla == '#') {                 // Confirma o ID com a tecla '#'
                int id = idStr.toInt();         // Converte a string para número
                if (id > 0 && id <= 240) {      // Verifica se o ID é válido
                    return id;
                } else {
                    lcd.clear();
                    lcd.print("ID invalido!");
                    wait(2000);
                    lcd.clear();
                    lcd.print("Digite o ID:");
                    idStr = "";                 // Reseta o ID em caso de erro
                }
            } else if (tecla == '*') {          // Remove o último caractere com '*'
                if (idStr.length() > 0) {
                    idStr.remove(idStr.length() - 1);
                    lcd.clear();
                    lcd.print("ID: ");
                    lcd.print(idStr);
                }
            } else if (tecla == 'D') {          // Cancela a operação com 'D'
                lcd.clear();
                Serial.println("Cadastro cancelado.");
                return -1;
            } else if (isDigit(tecla)) {        // Adiciona números ao ID
                idStr += tecla;
                lcd.clear();
                lcd.print("ID: ");
                lcd.print(idStr);
            }
        }
    }
}
void iniciarCadastro() {
    int id = obterIdDoTeclado(); // Solicita o ID do usuário via teclado
    if (id == -1) return; // Cancela o cadastro se o ID for inválido ou operação cancelada

    if (modoAcesso == "A") { // Cadastro de digitais
        lcd.clear();
        lcd.print("Cadastro Digital:"); // Exibe mensagem de cadastro no LCD
        if (biometria.cadastrarDigital(id)) { // Tenta cadastrar a digital
            Serial.println("Digital cadastrada com sucesso."); // Confirmação no monitor serial
            lcd.clear();
            lcd.print("Digital cadastrada"); // Confirmação no LCD
            wait(2000); // Aguarda antes de retornar ao menu
        } else {
            Serial.println("Falha no cadastro da digital."); // Erro no monitor serial
            lcd.clear();
            lcd.print("Erro no cadastro!"); // Erro no LCD
            wait(2000);
        }
    } else if (modoAcesso == "B") { // Cadastro de RFID
        lcd.clear();
        lcd.print("Cadastro RFID:"); // Exibe mensagem de cadastro no LCD
        String uid = rfid.lerUID(); // Lê o UID do cartão
        rfid.cadastrarCartao(uid); // Cadastra o UID
        if (uid != "" && rfid.cadastrarCartao(uid)) { // Confirma se o UID foi cadastrado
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
    cadastroEmAndamento = false; // Finaliza o estado de cadastro
}


void cadastrarRFID() {
    cadastroEmAndamento = true; // Indica que o cadastro está em andamento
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
    cadastroEmAndamento = false; // Finaliza o estado de cadastro
}


void validarAcessoDigital() {
    int digitalLida = biometria.verificarDigital(); // Verifica a digital no sensor biométrico
    if (digitalLida != -1) { // Se uma digital for detectada
        int idBiometria = biometria.verificarDigital(); // Lê o ID da digital
        if (idBiometria != -1) { // Verifica se a digital está cadastrada
            googleSheets.enviarDados("Biometria", String(idBiometria)); // Envia os dados ao Google Sheets
            enviarDadosMQTT(String(idBiometria), "Biometria"); // Publica os dados via MQTT
            rele.destrancar(); // Destranca a porta
            tempoDestrancado = millis(); // Armazena o tempo em que a porta foi destrancada
            Serial.println("Acesso concedido por digital."); // Mensagem no monitor serial
            lcd.clear();
            lcd.print("Acesso concedido!"); // Mensagem no LCD
            lastInteractionTime = millis(); // Atualiza o tempo de interação
        } else {
            lcd.clear();
            lcd.print("Digital nao reconhecida."); // Mensagem de erro no LCD
            lastInteractionTime = millis();
        }
    }
}


void validarAcessoRFID() {
    String uid = rfid.lerUID(); // Lê o UID do cartão
    if (uid != "") { // Se um cartão for detectado
        String uidExistente = rfid.lerCartaoCadastrado(); // Lê o UID armazenado
        if (uidExistente == uid) { // Verifica se o UID está cadastrado
            Serial.println("Cartão reconhecido com UID: " + uid); // Mensagem de sucesso no monitor serial
            googleSheets.enviarDados("RFID", uid); // Envia os dados ao Google Sheets
            enviarDadosMQTT(uid, "RFID"); // Publica os dados via MQTT
            rele.destrancar(); // Destranca a porta
            tempoDestrancado = millis(); // Armazena o tempo em que a porta foi destrancada
            lcd.clear();
            lcd.print("Acesso concedido!"); // Mensagem no LCD
            lastInteractionTime = millis(); // Atualiza o tempo de interação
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
    tecla = teclado.obterTecla(); // Lê a tecla pressionada
    if (tecla && tecla != 'C') { // Se uma tecla válida for pressionada
        lcd.print("Senha"); // Exibe a senha no LCD
        if (tecla == '#') { // Confirma a senha com '#'
            if (senhaAtual == "1234") { // Verifica se a senha está correta
                googleSheets.enviarDados("Senha", "1234"); // Envia os dados ao Google Sheets
                rele.destrancar(); // Destranca a porta
                tempoDestrancado = millis(); // Armazena o tempo em que a porta foi destrancada
                Serial.println("Acesso concedido por senha."); // Mensagem de sucesso no monitor serial
                lcd.clear();
                lcd.print("Acesso concedido!"); // Mensagem de sucesso no LCD
                senhaAtual = ""; // Reseta a senha digitada
                lastInteractionTime = millis(); // Atualiza o tempo de interação
                enviarDadosMQTT(senhaAtual, "Senha"); // Publica os dados via MQTT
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

void cadastrar() {
    if (tecla == 'C') { // Se a tecla 'C' for pressionada
        escolherFormaDeAcesso(); // Inicia o processo de seleção do modo de cadastro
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
    lcd.mensagemInicial(); // Exibe uma mensagem inicial no LCD
}

void loop() {
    // Lê a tecla pressionada no teclado matricial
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

    // Verifica se o botão de cadastro foi pressionado e inicia o processo de cadastro
    cadastrar();
}