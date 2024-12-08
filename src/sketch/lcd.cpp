#include "lcd.h"

void LCD::inicializar() {
    init();
    backlight();
    mensagemInicial();
}

// Mensagem de estado padrão do LCD
void LCD::mensagemInicial() {
    setCursor(0, 0);
    print("Utilize sua     ");
    setCursor(0, 1);
    print("forma de acesso.");
}

// Atualiza display para senha digitada
void LCD::atualizarDisplaySenha(const String &senhaDigitada) {
    setCursor(0, 0);
    print("Digite a senha: ");
    setCursor(0, 1);
    print("                "); // Limpa a linha
    setCursor(0, 1);
    for (size_t i = 0; i < senhaDigitada.length(); i++) {
        print('*');
    }
}



// Mensagens padrão para diferentes acessos
// Exemplo: i = 1; mensagem: Aluno \n aguarde!
void LCD::atualizarDisplayTipoAcesso(int i) {
    // Array de mensagens para diferentes tipos de acesso.
    const char* messages[4][2] = {
        {"Colaborador ", "Bem-vindo!"},
        {"Aluno ", "Aguarde!"},
        {"Digital não", "reconhecida"},
        {"Aluno", "Acesso liberado"}
    };

    clear();         // Limpa o display.
    setCursor(0, 0); // Move o cursor para a primeira linha.
    print(messages[i][0]); // Exibe a primeira parte da mensagem.
    setCursor(0, 1); // Move o cursor para a segunda linha.
    print(messages[i][1]); // Exibe a segunda parte da mensagem.
}

// Retorna ao estado padrão após screenTimeout
void LCD::atualizarDisplay(unsigned long lastInteractionTime) {
    const unsigned long screenTimeout = 5000;  // Tempo limite de 5 segundos para o display

    // Verifica se o tempo ocioso ultrapassou o limite.
    if (millis() - lastInteractionTime > screenTimeout) {
        mensagemInicial(); // Redefine para a mensagem inicial.
    }
}