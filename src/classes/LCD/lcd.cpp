#include "lcd.h"

void LCD::LCDBegin(){
    lcd.init();
    lcd.backlight();
    //mensagemInicial();
}

void LCD::mensagemInicial(){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Utilize sua forma");
    lcd.setCursor(0, 1);
    lcd.print("de acesso.");
}

void LCD::atualizarDisplaySenha(const String &senhaDigitada) {
    lcd.clear();
    lcd.print("Digite a senha:");
    lcd.setCursor(0, 1);
    for (size_t i = 0; i < senhaDigitada.length(); i++) {
        lcd.print('*');  // Exibe '*' para cada caractere digitado
    }
    lcdLigado = true;
    lastInteractionTime = millis();
}

void LCD::atualizarDisplayTipoAcesso(int i){
    const char* messages[4][2] = {
        {"Colaborador ", "Bem-vindo!"},
        {"Aluno ", "Aguarde!"},
        {"Digital não", "reconhecida"},
        {"Aluno", "Acesso liberado"}
    };

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(messages[i][0]);
    lcd.setCursor(0, 1);
    lcd.print(messages[i][1]);
    Serial.print("Botão ");
    Serial.print(i + 1);
    Serial.println(" pressionado, Mensagem exibida");
    lcdLigado = true;
    lastInteractionTime = millis();
}

// void LCD::atualizarDisplayRFID() {
//     lcd.clear();
//     lcd.setCursor(0, 0);
//     lcd.print("Aproxime seu RFID");
//     lcdLigado = true;
//     lastInteractionTime = millis();
// }

void LCD::atualizarDisplay() {
    unsigned long currentTime = millis();
    if (lcdLigado && currentTime - lastInteractionTime > screenTimeout) {
        mensagemInicial();
        lcdLigado = false;
    }
}
