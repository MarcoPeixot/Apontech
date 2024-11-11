#include "lcd.h"

void LCD::LCDBegin() {
    init();
    backlight();
    mensagemInicial();
}

void LCD::mensagemInicial() {
    clear();
    setCursor(0, 0);
    print("Utilize sua forma");
    setCursor(0, 1);
    print("de acesso.");
}

void LCD::atualizarDisplaySenha(const String &senhaDigitada) {
    clear();
    print("Digite a senha:");
    setCursor(0, 1);
    for (size_t i = 0; i < senhaDigitada.length(); i++) {
        print('*');
    }
}

void LCD::atualizarDisplayTipoAcesso(int i) {
    const char* messages[4][2] = {
        {"Colaborador ", "Bem-vindo!"},
        {"Aluno ", "Aguarde!"},
        {"Digital não", "reconhecida"},
        {"Aluno", "Acesso liberado"}
    };

    clear();
    setCursor(0, 0);
    print(messages[i][0]);
    setCursor(0, 1);
    print(messages[i][1]);
}

void LCD::atualizarDisplay() {
    static unsigned long lastInteractionTime = millis();
    const unsigned long screenTimeout = 5000;  // Tempo limite de 5 segundos para o display

    if (millis() - lastInteractionTime > screenTimeout) {
        mensagemInicial();
    }
}
