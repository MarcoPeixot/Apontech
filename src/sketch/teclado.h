#ifndef TECLADO_H
#define TECLADO_H

#include <Arduino.h>
#include <Keypad.h>

class Teclado {
  private:
    Keypad* teclado;
    String senhaDigitada;

  public:
    // Construtor
    Teclado(byte* linhas, byte* colunas, char keys[4][4]);

    // Métodos
    char obterTecla();
    void adicionarTecla(char tecla);
    void apagarUltimaTecla();
    String getSenhaDigitada();
    void limparSenha();
    int verificarTeclado();
};

#endif