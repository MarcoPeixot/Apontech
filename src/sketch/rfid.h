#ifndef RFID_H
#define RFID_H

#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include "rele.h"
#include <Arduino.h> // Certifique-se de incluir Arduino.h para usar String

class RFID {
public:
    RFID(int ssPin, int rstPin, int btnPin, Rele* rel);

    void RFIDBegin();
    void initEEPROM();          // Adicionado para inicializar a EEPROM
    bool cadastrarCartao(String uid);
    bool verificarCartao();
    bool atualizarCartao(String uid);
    bool deletarCartao();               // Corrigido para não aceitar parâmetros
    String lerUID();
    String lerCartaoCadastrado();       // Adicionado para ler UID da EEPROM
    void listarCadastrados();

private:
    int SS_PIN;
    int RST_PIN;
    int BTN_PIN;
    int size;
    MFRC522 mfrc522;
    Rele* rele;
};

#endif
