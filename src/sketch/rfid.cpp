#include "rfid.h"
#include <EEPROM.h>

RFID::RFID(int ssPin, int rstPin, int btnPin, Rele* rel, LCD* lcdDisplay)
    : SS_PIN(ssPin), RST_PIN(rstPin), BTN_PIN(btnPin), mfrc522(ssPin, rstPin), rele(rel), lcd(lcdDisplay) {}

// Função para inicializar a EEPROM e definir o tamanho desejado
void RFID::initEEPROM() {
    size = 512;
    EEPROM.begin(size);
}

int RFID::findFreeEEPROMSpace(int length) {
    for (int addr = 0; addr <= EEPROM.length() - length; addr++) {
        if (EEPROM.read(addr) == 255) {  // EEPROM vazio retorna 255
            bool spaceIsFree = true;
            for (int i = 1; i < length; i++) {
                if (EEPROM.read(addr + i) != 255) {
                    spaceIsFree = false;
                    break;
                }
            }
            if (spaceIsFree) {
                return addr;
            }
        }
    }
    return -1;  // EEPROM cheio
}

void RFID::saveUIDtoEEPROM(const String& uid) {
    int addr = findFreeEEPROMSpace(uid.length() + 1); // +1 para armazenar o terminador nulo

    if (addr == -1) {
        Serial.println("EEPROM cheio!");
        lcd->clear();
        lcd->setCursor(0, 0);
        lcd->print("EEPROM cheio!");
        return;
    }

    for (int i = 0; i < uid.length(); i++) {
        EEPROM.write(addr + i, uid[i]);
    }
    EEPROM.write(addr + uid.length(), '\0'); // Adiciona o terminador nulo
    EEPROM.commit();
    Serial.println("UID salvo no EEPROM!");
    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print("UID salvo!");
}

// Função para cadastrar um cartão
bool RFID::cadastrarCartao() {
    String uid = "";
    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print("Posicione o");
    lcd->setCursor(0, 1);
    lcd->print("cartao no sensor");
    unsigned long tempoInicio = millis();

    // Aguarda até que o cartão seja colocado
    while (uid == "") {
        uid = lerUID();
        if (uid == "") {
            if (millis() - tempoInicio >= 100) {  // Verifica a cada 100ms
                Serial.print(".");
                tempoInicio = millis(); // Reinicia o tempo
            }
        } else {
            Serial.println("Cartão lido!");
            lcd->clear();
            lcd->setCursor(0, 0);
            lcd->print("Cartao lido");

            // Salva o UID no próximo espaço livre do EEPROM
            saveUIDtoEEPROM(uid);
            return true;  // Indica que o cartão foi cadastrado com sucesso
        }
    }
    return false; // Caso não seja lido corretamente
}

// Função para verificar se um cartão é válido
bool RFID::verificarCartao() {
    String uid = lerUID();
    if (uid != "") {
        String uids = lerTodosCartoesCadastrados();

        // Verifica se o UID lido está na lista de UIDs cadastrados
        if (uids.indexOf(uid) >= 0) {
            Serial.println("Cartão reconhecido com UID: " + uid);
            rele->destrancar();
            return true;
        }

        Serial.println("Cartão não reconhecido.");
    }
    return false;
}

// Função para ler o UID salvo na EEPROM
String RFID::lerCartaoCadastrado() {
    String uid = "";
    for (int i = 0; i < size; i++) {
        byte data = EEPROM.read(i);
        if (data == '\0') break; // Fim do UID
        uid += char(data); // Converte o byte em caractere
    }
    return uid;
}

// Inicializa o RFID
void RFID::RFIDBegin() {
    SPI.begin();
    mfrc522.PCD_Init();
    Serial.println("RFID inicializado.");
}

// Lê o UID do cartão presente
String RFID::lerUID() {
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
        return "";
    }
    String uid = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        uid += String(mfrc522.uid.uidByte[i], HEX);
    }
    mfrc522.PICC_HaltA();
    Serial.println("UID lido: " + uid); // Confirmação de UID lido
    return uid;
}

bool RFID::atualizarCartao(String uid) {
    if (deletarCartao()) {
        return cadastrarCartao();
    }
    return false;
}

// Remove o UID da EEPROM (define como '\0')
bool RFID::deletarCartao() {
    for (int i = 0; i < 16; i++) {
        EEPROM.write(i, '\0'); // Limpa a posição da EEPROM
    }
    EEPROM.commit(); // Grava as alterações na EEPROM
    Serial.println("Cartão deletado.");
    return true;
}

String RFID::lerTodosCartoesCadastrados() {
    String uids = "";
    String uidAtual = "";
    
    for (int i = 0; i < size; i++) {
        byte data = EEPROM.read(i);
        if (data == '\0') { // Delimitador
            if (uidAtual.length() > 0) {
                uids += uidAtual + ",";
                uidAtual = ""; // Reseta para o próximo UID
            }
        } else {
            uidAtual += char(data);
        }
    }
    return uids; // Retorna todos os UIDs concatenados
}

void RFID::listarCadastrados(){
  Serial.println("Conteúdo da EEPROM:");
  for (int i = 0; i < size; i++) {
    byte valor = EEPROM.read(i); // Lê um byte da posição i
    if (valor != 0xFF) { // Opcional: Ignora valores não utilizados (0xFF é o padrão de EEPROM limpa)
      Serial.print("Endereço ");
      Serial.print(i);
      Serial.print(": ");
      Serial.println(valor, HEX); // Imprime em hexadecimal (pode ser DEC para decimal)
    }
  }
}
