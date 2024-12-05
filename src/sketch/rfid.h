#ifndef RFID_H
#define RFID_H

#include <MFRC522.h>             // Biblioteca para o controle do módulo RFID
#include <LiquidCrystal_I2C.h>   // Biblioteca para controle de displays LCD via I2C
#include "rele.h"                // Inclui o cabeçalho da classe Rele para controle do relé
#include <Arduino.h>             // Biblioteca essencial para manipulação de Strings e funções do Arduino

// Definição da classe RFID
class RFID {
public:
    // Construtor: Inicializa os pinos do RFID e associa um objeto Rele
    RFID(int ssPin, int rstPin, int btnPin, Rele* rel);

    // Métodos públicos
    void RFIDBegin();                     // Inicializa o módulo RFID
    void initEEPROM(int size);            // Configura o tamanho da memória EEPROM
    bool cadastrarCartao(String uid);     // Cadastra um novo cartão (UID) na EEPROM
    bool verificarCartao();               // Verifica se o cartão presente é válido
    bool atualizarCartao(String uid);     // Atualiza o UID armazenado na EEPROM
    bool deletarCartao();                 // Remove o UID armazenado na EEPROM
    String lerUID();                      // Lê o UID do cartão presente
    String lerCartaoCadastrado();         // Recupera o UID armazenado na EEPROM

private:
    // Atributos privados
    int SS_PIN;                           // Pino de controle SS do módulo RFID
    int RST_PIN;                          // Pino de reset do módulo RFID
    int BTN_PIN;                          // Pino do botão associado ao RFID
    MFRC522 mfrc522;                      // Objeto da biblioteca MFRC522 para o controle do RFID
    Rele* rele;                           // Ponteiro para o objeto Rele para controle do relé
};

#endif // Finaliza a inclusão condicional para evitar redefinições da classe
