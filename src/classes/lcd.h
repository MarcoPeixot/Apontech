#ifndef LCD_H
#define LCD_H

#include "Arduino.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

class LCD {
private:
    LiquidCrystal_I2C lcd;
    bool lcdLigado = false;
    unsigned long lastInteractionTime = 0;
    const unsigned long screenTimeout = 5000; // Timeout de exemplo de 5 segundos
public:
    LCD() : lcd(0x27, 16, 2) {} // Inicializa o lcd com o endereço e o tamanho do display
    void LCDBegin();
    void mensagemInicial();
    void atualizarDisplaySenha(const String &senhaDigitada);
    void atualizarDisplayTipoAcesso(int i);
    //void atualizarDisplayRFID();
    void atualizarDisplay();
};

#endif
