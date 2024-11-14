#ifndef BIOMETRIA_H
#define BIOMETRIA_H

#include <Adafruit_Fingerprint.h>
#include <HardwareSerial.h>
#include "rele.h"
#include "lcd.h"  // Altere para incluir o arquivo da classe LCD

class Biometria {
  private:
    Adafruit_Fingerprint* sensorDigital;
    Rele rele;
    LCD* lcd;  // Altere para usar o tipo LCD

  public:
    Biometria(HardwareSerial &serial, int pinoRele, LCD* lcdDisplay);  // Altere o tipo do parâmetro para LCD*
    bool cadastrarDigital(int id); 
    int verificarDigital();      
    bool atualizarDigital(int id);
    bool deletarDigital(int id);         
    bool inicializar();
    int getUltimoID();

    void destrancarRele() { rele.destrancar(); }
    void trancarRele() { rele.trancar(); }
    void atualizarRele() { rele.atualizar(); }
};

#endif
