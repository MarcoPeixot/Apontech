#ifndef LCD_H
#define LCD_H

#include <LiquidCrystal_I2C.h>

class LCD : public LiquidCrystal_I2C {
public:
    LCD() : LiquidCrystal_I2C(0x27, 16, 2) {}  // Endereço I2C e tamanho do display
    void LCDBegin();
    void mensagemInicial();
    void atualizarDisplaySenha(const String &senhaDigitada);
    void atualizarDisplayTipoAcesso(int i);
    void atualizarDisplay(unsigned long lastInteractionTime);
};

#endif
