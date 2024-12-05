#include "ControlLEDs.h"

// Construtor da classe ControlLEDs
// Inicializa a classe associando o pino que controlará o LED.
ControlLEDs::ControlLEDs(int pin) {
    ledPin = pin; // Define o pino do LED.
}

// Configurações iniciais para o LED.
void ControlLEDs::begin() {
    ledState = LOW;               // Define o estado inicial do LED como desligado.
    screenTimeout = 2000;         // Tempo de timeout padrão para desligar o LED (em milissegundos).
    pinMode(ledPin, OUTPUT);      // Configura o pino do LED como saída.
    digitalWrite(ledPin, ledState); // Garante que o LED esteja desligado inicialmente.
}

// Liga o LED e registra o tempo de ativação.
void ControlLEDs::ligarLED() {
    ledState = HIGH;              // Atualiza o estado do LED para ligado.
    ledOnTime = millis();         // Registra o tempo atual como o momento em que o LED foi ligado.
    digitalWrite(ledPin, ledState); // Liga o LED fisicamente no pino.
}

// Desliga o LED.
void ControlLEDs::desligarLED() {
    ledState = LOW;               // Atualiza o estado do LED para desligado.
    digitalWrite(ledPin, ledState); // Desliga o LED fisicamente no pino.
}

// Atualiza o estado do LED com base no tempo de timeout.
void ControlLEDs::atualizarLED() {
    // Verifica se o LED está ligado e se o tempo de timeout foi excedido.
    if (ledState == HIGH && (millis() - ledOnTime >= screenTimeout)) {
        desligarLED();            // Desliga o LED se o tempo limite foi atingido.
    }
}

// Alterna o estado do LED entre ligado e desligado.
void ControlLEDs::alternarLED() {
    ledState = !ledState;         // Inverte o estado atual do LED.
    digitalWrite(ledPin, ledState); // Atualiza o estado físico do LED no pino.
}