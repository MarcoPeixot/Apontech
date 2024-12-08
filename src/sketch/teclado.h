#ifndef TECLADO_H
#define TECLADO_H

#include <Arduino.h>
#include <I2CKeyPad.h>
#include <Wire.h>

// Definição da classe Teclado
class Teclado {
  private:
    I2CKeyPad keyPad;
    String senhaDigitada;

  public:
    // Construtor
    Teclado();

    // Métodos
    char obterTecla();
    bool inicializar(); // Mudei para bool para indicar sucesso/falha
    void adicionarTecla(char tecla);
    void apagarUltimaTecla();
    String getSenhaDigitada();
    void limparSenha();
};

#endif // Finaliza a inclusão condicional para evitar múltiplas definições
