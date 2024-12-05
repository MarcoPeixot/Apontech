#ifndef LCD_H
#define LCD_H

#include <LiquidCrystal_I2C.h> // Inclui a biblioteca para controle de displays LCD via I2C

// Declaração da classe LCD, que herda funcionalidades da classe LiquidCrystal_I2C
class LCD : public LiquidCrystal_I2C {
public:
    // Construtor da classe LCD
    // Inicializa o display com o endereço I2C (0x27) e dimensões de 16 colunas por 2 linhas
    LCD() : LiquidCrystal_I2C(0x27, 16, 2) {}

    // Declaração de métodos públicos
    void LCDBegin(); // Método para inicializar o display
    void mensagemInicial(); // Método para exibir uma mensagem inicial no display
    void atualizarDisplaySenha(const String &senhaDigitada); // Atualiza o display com a senha digitada pelo usuário
    void atualizarDisplayTipoAcesso(int i); // Atualiza o display com o tipo de acesso selecionado
    void atualizarDisplay(unsigned long lastInteractionTime); // Atualiza o display com base no tempo da última interação
};

#endif // Finaliza a inclusão condicional para evitar múltiplas inclusões da definição de LCD
