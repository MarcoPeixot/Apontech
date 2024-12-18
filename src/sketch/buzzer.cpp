#include "buzzer.h"

Buzzer::Buzzer(int pin) {
    buzzerPin = pin;
    screenTimeout = 50;
    pinMode(buzzerPin, OUTPUT);
}

void Buzzer::ligarBuzzer(int freq, unsigned long tempoLigado) {
    tone(buzzerPin, freq);
    unsigned long tempoInicial = millis();
    unsigned long tempoAtual = millis();
    while (tempoAtual - tempoInicial < tempoLigado) {
      tempoAtual = millis();
    }
    noTone(buzzerPin);
}
