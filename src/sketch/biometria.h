#ifndef BIOMETRIA_H
#define BIOMETRIA_H

#include <Adafruit_Fingerprint.h>
#include <HardwareSerial.h>
#include "rele.h"
#include "lcd.h"
#include "ControlLEDs.h"

class Biometria {
  private:
    Adafruit_Fingerprint* sensorDigital;
    Rele rele;
    LCD* lcd;
    ControlLEDs* ledVermelho;
    ControlLEDs* ledVerde;

  public:
    Biometria(HardwareSerial &serial, int pinoRele, LCD* lcdDisplay, ControlLEDs* ledVermelho, ControlLEDs* ledVerde);
    bool cadastrarDigital(); 
    int verificarDigital();   
    bool atualizarDigital(int id);
    bool deletarDigital(int id);         
    bool inicializar();
    int getUltimoID();
    int proximaIdDisponivel();
};

#endif
