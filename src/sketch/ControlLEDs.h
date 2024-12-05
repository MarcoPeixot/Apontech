#ifndef ControlLEDs_h
#define ControlLEDs_h

#include "Arduino.h" // Inclui a biblioteca principal do Arduino, necessária para funções como millis() e pinMode().

// Declaração da classe ControlLEDs, usada para controlar LEDs com funcionalidades adicionais.
class ControlLEDs {
  public:
    // Variáveis públicas da classe.
    int ledPin;                 // Pino digital no qual o LED está conectado.
    int ledState;               // Estado atual do LED (HIGH ou LOW).
    unsigned long ledOnTime;    // Tempo em que o LED foi ligado (em milissegundos, usando millis()).
    unsigned long screenTimeout; // Tempo máximo que o LED permanecerá ligado antes de desligar automaticamente.

    // Construtor: inicializa a classe com o pino do LED.
    ControlLEDs(int pin);

    // Métodos para controle do LED.
    void begin();               // Inicializa o LED, configurando o pino e definindo o estado inicial.
    void ligarLED();            // Liga o LED e registra o momento da ativação.
    void desligarLED();         // Desliga o LED.
    void atualizarLED();        // Verifica o tempo de timeout e desliga o LED se necessário.
    void alternarLED();         // Alterna o estado do LED entre ligado e desligado.
};

#endif
