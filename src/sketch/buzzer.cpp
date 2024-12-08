#include "buzzer.h"

Buzzer::Buzzer(int pin) {
    buzzerPin = pin;
}

void Buzzer::begin() {
    buzzerState = LOW;
    screenTimeout = 2000;
    pinMode(buzzerPin, OUTPUT);
    digitalWrite(buzzerPin, buzzerState);
}

void Buzzer::ligarBuzzer() {
    buzzerState = HIGH;
    buzzerOnTime = millis();
    digitalWrite(buzzerPin, buzzerState);
}

void Buzzer::desligarBuzzer() {
    buzzerState = LOW;
    digitalWrite(buzzerPin, buzzerState);
}

void Buzzer::atualizarBuzzer(unsigned long tempoLigado) {
    if (buzzerState == HIGH && (millis() - tempoLigado >= screenTimeout)) {
        desligarBuzzer();
    }
}

void Buzzer::alternarBuzzer() {
    buzzerState = !buzzerState;
    digitalWrite(buzzerPin, buzzerState);
}
