#include "controllButton.h"

// Construtor da classe ControllButton.
// Inicializa o botão com o pino de entrada, uma função de callback e configura os estados iniciais.
ControllButton::ControllButton(int pin, void (*callback)()) {
    buttonPin = pin;               // Define o pino onde o botão está conectado.
    funcPtr = callback;            // Armazena o ponteiro para a função de callback que será executada ao pressionar o botão.
    debounceDelay = 50;            // Tempo de debounce (em milissegundos) para evitar leituras erradas ao pressionar o botão.
    buttonState = LOW;             // Estado inicial do botão.
    lastButtonState = LOW;         // Estado anterior do botão.
    lastDebounceTime = 0;          // Tempo da última mudança no estado do botão.
}

// Configura o pino do botão como entrada.
void ControllButton::beginButton() {
    pinMode(buttonPin, INPUT);     // Configura o pino do botão como entrada para leitura.
}

// Método que verifica o estado do botão e executa a função de callback se necessário.
void ControllButton::checkButton() {
    currentTime = millis();        // Obtém o tempo atual em milissegundos.
    int reading = digitalRead(buttonPin);  // Lê o estado atual do botão (HIGH ou LOW).

    // Verifica se o estado do botão mudou desde a última leitura.
    if (reading != lastButtonState) {
        lastDebounceTime = currentTime;    // Atualiza o tempo da última mudança.
    }

    // Verifica se o tempo desde a última mudança excedeu o tempo de debounce.
    if ((currentTime - lastDebounceTime) > debounceDelay) {
        // Executa a função de callback se o botão foi pressionado (mudança de LOW para HIGH).
        if (reading == HIGH && buttonState == LOW) {
            funcPtr();  // Chama a função de callback associada ao botão.
        }
        buttonState = reading;  // Atualiza o estado atual do botão.
    }

    lastButtonState = reading;  // Armazena o estado do botão para a próxima verificação.
}