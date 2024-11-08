#ifndef RELE_H
#define RELE_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

class Rele {
  private:
    int pinoRele;
    LiquidCrystal_I2C* lcd;
    unsigned long tempoDestrancado;  // Armazena o tempo de destrancamento
    const unsigned long DURACAO_DESTRANCADO = 5000;  // Duração de destrancamento em milissegundos

  public:
    // Construtor da classe
    Rele(int pino, LiquidCrystal_I2C* lcdDisplay);

    // Métodos para destrancar e trancar
    void destrancar();
    void trancar();
    void atualizar();  // Verifica se deve trancar automaticamente
};

#endif
