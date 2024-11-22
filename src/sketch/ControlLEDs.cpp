#include "ControlLEDs.h"

ControlLEDs::ControlLEDs(int pin) {
    ledPin = pin;
}

void ControlLEDs::begin() {
    ledState = LOW;
    screenTimeout = 2000;
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, ledState);
}

void ControlLEDs::ligarLED() {
    ledState = HIGH;
    ledOnTime = millis();
    digitalWrite(ledPin, ledState);
}

void ControlLEDs::desligarLED() {
    ledState = LOW;
    digitalWrite(ledPin, ledState);
}

void ControlLEDs::atualizarLED(unsigned long tempoLigado) {
    if (ledState == HIGH && (millis() - tempoLigado >= screenTimeout)) {
        desligarLED();
    }
}

void ControlLEDs::alternarLED() {
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
}
