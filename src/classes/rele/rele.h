#ifndef RELE_H
#define RELE_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

class Rele
{
private:
  int pinoRele;
  LiquidCrystal_I2C* lcd;


public:
    Rele(int pino, LiquidCrystal_I2C* lcd);
    
    // Métodos para trancar e destrancar
    void destrancar();
    void trancar();
};

#endif