#ifndef buzzer_h
#define buzzer_h

#include "Arduino.h"

class Buzzer {
  public:
    int buzzerPin;
    int buzzerState;
    unsigned long buzzerOnTime;
    unsigned long screenTimeout;

    Buzzer(int pin);
    void begin();
    void ligarBuzzer();
    void desligarBuzzer();
    void atualizarBuzzer(unsigned long tempoLigado);
    void alternarBuzzer();
};

#endif
