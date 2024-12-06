#ifndef BIOMETRIA_H
#define BIOMETRIA_H

#include <Adafruit_Fingerprint.h>
#include <HardwareSerial.h>
#include "rele.h"
#include "lcd.h"  // Altere para incluir o arquivo da classe LCD
#include "ControlLEDs.h"

class Biometria {
  private:
    Adafruit_Fingerprint* sensorDigital;
    Rele rele;
    LCD* lcd;  // Altere para usar o tipo LCD
    ControlLEDs* ledVermelho;

  public:
    Biometria(HardwareSerial &serial, int pinoRele, LCD* lcdDisplay, ControlLEDs* ledCtr);  // Altere o tipo do parâmetro para LCD*
    bool cadastrarDigital(); 
    int verificarDigital();   
    bool atualizarDigital(int id);
    bool deletarDigital(int id);         
    bool inicializar();
    int getUltimoID();
    int proximaIdDisponivel();
};

#endif
