#ifndef ControlButton_h
#define ControlButton_h

#include "Arduino.h" // Inclui a biblioteca Arduino para uso das funções básicas (ex.: millis, pinMode, digitalRead).

// Declaração da classe ControllButton, que gerencia a interação com um botão com suporte a debounce.
class ControllButton {
    public:
        // Variáveis públicas para armazenar o estado e configuração do botão.
        int buttonPin;             // Pino ao qual o botão está conectado.
        int buttonState;           // Estado atual do botão (HIGH ou LOW).
        int lastButtonState;       // Último estado lido do botão.
        unsigned long currentTime; // Tempo atual em milissegundos.
        unsigned long lastDebounceTime; // Tempo da última mudança no estado do botão.
        unsigned long debounceDelay;   // Tempo de debounce (em milissegundos) para evitar leituras erradas.

        // Ponteiro para a função de callback que será executada ao pressionar o botão.
        void (*funcPtr)();

        // Construtor da classe. Inicializa o botão com pino, função de callback e outras variáveis.
        ControllButton(int pin, void (*callback)());

        // Função que configura o pino do botão como entrada.
        void beginButton();

        // Função que verifica o estado do botão e executa a função de callback se necessário.
        void checkButton();
};

#endif