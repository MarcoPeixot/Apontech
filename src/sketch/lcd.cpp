#include "lcd.h"

// Método que inicializa o LCD e exibe uma mensagem inicial.
void LCD::LCDBegin() {
    init();        // Inicializa o LCD.
    backlight();   // Liga a luz de fundo do display.
    mensagemInicial(); // Exibe a mensagem inicial padrão.
}

// Método para exibir a mensagem inicial no display.
void LCD::mensagemInicial() {
    clear();         // Limpa o display.
    setCursor(0, 0); // Move o cursor para a primeira linha.
    print("Utilize sua forma"); // Exibe a primeira linha da mensagem.
    setCursor(0, 1); // Move o cursor para a segunda linha.
    print("de acesso.");       // Exibe a segunda linha da mensagem.
}

// Método para atualizar o display ao digitar uma senha.
// Parâmetro:
// - senhaDigitada: A senha parcial ou completa digitada pelo usuário.
void LCD::atualizarDisplaySenha(const String &senhaDigitada) {
    clear();         // Limpa o display.
    print("Digite a senha:"); // Mensagem para o usuário.
    setCursor(0, 1); // Move o cursor para a segunda linha.

    // Exibe a senha digitada como asteriscos (*) para ocultar os caracteres.
    for (size_t i = 0; i < senhaDigitada.length(); i++) {
        print('*');
    }
}

// Método para atualizar o display com base no tipo de acesso.
// Parâmetro:
// - i: Índice que define qual mensagem será exibida.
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

// Método para redefinir o display para a mensagem inicial após um tempo ocioso.
// Parâmetro:
// - lastInteractionTime: Marca de tempo da última interação.
void LCD::atualizarDisplay(unsigned long lastInteractionTime) {
    const unsigned long screenTimeout = 3000; // Tempo de espera em milissegundos.

    // Verifica se o tempo ocioso ultrapassou o limite.
    if (millis() - lastInteractionTime > screenTimeout) {
        mensagemInicial(); // Redefine para a mensagem inicial.
    }
}
