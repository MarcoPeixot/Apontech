#include "rfid.h"
#include <EEPROM.h>

RFID::RFID(int ssPin, int rstPin, int btnPin, Rele* rel)
    : SS_PIN(ssPin), RST_PIN(rstPin), BTN_PIN(btnPin), mfrc522(ssPin, rstPin), rele(rel) {}

// Função para inicializar a EEPROM e definir o tamanho desejado
void RFID::initEEPROM() {
    size = 512;
    EEPROM.begin(size);
}

// Função para cadastrar um cartão
bool RFID::cadastrarCartao(String uid) {
    if (uid != "") {
        // Verificar se o cartão já está cadastrado
        String uidExistente = lerCartaoCadastrado();
        if (uidExistente == uid) {
            Serial.println("Cartão já cadastrado com UID: " + uid);
            return false; // Retorna false se o UID já está cadastrado
        }

        // Salvar o novo UID na EEPROM
        for (int i = 0; i < uid.length(); i++) {
            EEPROM.write(i, uid[i]);
        }
        EEPROM.commit(); // Grava as alterações na EEPROM

        Serial.println("Cartão cadastrado com UID: " + uid);
        return true;
    }

    Serial.println("Erro: UID vazio. Cadastro falhou.");
    return false;
}

// Função para verificar se um cartão é válido
bool RFID::verificarCartao() {
    String uid = lerUID();
    if (uid != "") {
        String uidExistente = lerCartaoCadastrado();

        // Verifica se o UID está cadastrado
        if (uidExistente == uid) {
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
    for (int i = 0; i < 16; i++) { // Supondo que o UID tenha até 16 caracteres
        char c = EEPROM.read(i);
        if (c != '\0') {
            uid += c;
        } else {
            break;
        }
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
        return cadastrarCartao(uid);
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
