#ifndef TECLADO_H
#define TECLADO_H

#include <Arduino.h>
#include <I2CKeyPad.h>
#include <Wire.h>

class Teclado {
  private:
    I2CKeyPad keyPad;
    String senhaDigitada;

  public:
    // Construtor
    Teclado();

    // Métodos
    char obterTecla();
    void start();
    bool foiClicado();
    void adicionarTecla(char tecla);
    void apagarUltimaTecla();
    String getSenhaDigitada();
    void limparSenha();
    int verificarTeclado();
};

#endif