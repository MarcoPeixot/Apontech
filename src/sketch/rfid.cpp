#include "rfid.h"  // Inclui o cabeçalho da classe RFID
#include <EEPROM.h> // Biblioteca para manipular a memória EEPROM do microcontrolador

// Construtor da classe RFID
RFID::RFID(int ssPin, int rstPin, int btnPin, Rele* rel)
    : SS_PIN(ssPin), RST_PIN(rstPin), BTN_PIN(btnPin), mfrc522(ssPin, rstPin), rele(rel) {}
    // Inicializa os pinos do RFID (SS e RST), botão e associa o relé ao objeto RFID

// Função para inicializar a EEPROM e definir o tamanho desejado
void RFID::initEEPROM(int size) {
    EEPROM.begin(size); // Configura o tamanho da memória EEPROM a ser utilizada
}

// Função para cadastrar um cartão
bool RFID::cadastrarCartao(String uid) {
    if (uid != "") { // Verifica se o UID não está vazio
        // Ler UID existente na EEPROM
        String uidExistente = lerCartaoCadastrado();
        if (uidExistente == uid) { // Verifica se o cartão já está cadastrado
            Serial.println("Cartão já cadastrado com UID: " + uid);
            return false; // Impede duplicação de cadastro
        }

        // Salva o novo UID na EEPROM
        for (int i = 0; i < uid.length(); i++) {
            EEPROM.write(i, uid[i]); // Escreve cada caractere do UID
        }
        EEPROM.commit(); // Confirma a gravação na EEPROM

        Serial.println("Cartão cadastrado com UID: " + uid);
        return true; // Retorna sucesso no cadastro
    }

    Serial.println("Erro: UID vazio. Cadastro falhou.");
    return false; // Falha no cadastro devido a UID vazio
}

// Função para verificar se um cartão é válido
bool RFID::verificarCartao() {
    String uid = lerUID(); // Lê o UID do cartão presente
    if (uid != "") { // Verifica se o UID foi lido corretamente
        String uidExistente = lerCartaoCadastrado(); // Lê o UID armazenado na EEPROM

        if (uidExistente == uid) { // Compara o UID lido com o armazenado
            Serial.println("Cartão reconhecido com UID: " + uid);
            rele->destrancar(); // Destranca a porta se o cartão for reconhecido
            return true;
        }
        
        Serial.println("Cartão não reconhecido.");
    }
    return false; // Retorna falso se o cartão não for reconhecido ou UID estiver vazio
}

// Função para ler o UID armazenado na EEPROM
String RFID::lerCartaoCadastrado() {
    String uid = "";
    for (int i = 0; i < 16; i++) { // Supondo que o UID tenha até 16 caracteres
        char c = EEPROM.read(i); // Lê caractere por caractere da EEPROM
        if (c != '\0') { // Adiciona ao UID até encontrar um caractere nulo
            uid += c;
        } else {
            break;
        }
    }
    return uid; // Retorna o UID armazenado
}

// Inicializa o RFID
void RFID::RFIDBegin() {
    SPI.begin(); // Inicializa a comunicação SPI
    mfrc522.PCD_Init(); // Inicializa o módulo RFID
    Serial.println("RFID inicializado.");
}

// Função para ler o UID do cartão presente
String RFID::lerUID() {
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
        // Retorna vazio se não houver novo cartão ou leitura falhar
        return "";
    }
    String uid = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        // Converte cada byte do UID para formato hexadecimal
        uid += String(mfrc522.uid.uidByte[i], HEX);
    }
    mfrc522.PICC_HaltA(); // Para a comunicação com o cartão atual
    Serial.println("UID lido: " + uid); // Exibe o UID lido no console
    return uid; // Retorna o UID lido
}

// Atualiza o cartão na EEPROM, primeiro deletando o existente
bool RFID::atualizarCartao(String uid) {
    if (deletarCartao()) { // Deleta o cartão armazenado
        return cadastrarCartao(uid); // Cadastra o novo UID
    }
    return false; // Retorna falso se a deleção falhar
}

// Remove o UID armazenado na EEPROM
bool RFID::deletarCartao() {
    for (int i = 0; i < 16; i++) {
        EEPROM.write(i, '\0'); // Define as posições da EEPROM como nulas
    }
    EEPROM.commit(); // Confirma a exclusão na EEPROM
    Serial.println("Cartão deletado.");
    return true; // Retorna sucesso na exclusão
}
