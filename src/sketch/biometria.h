#ifndef BIOMETRIA_H
#define BIOMETRIA_H

// Inclui as bibliotecas necessárias para o funcionamento do sensor biométrico, do LCD e do módulo de relé.
#include <Adafruit_Fingerprint.h>  // Biblioteca para lidar com o sensor de impressão digital.
#include <HardwareSerial.h>        // Biblioteca para comunicação serial.
#include "rele.h"                  // Classe que gerencia o módulo de relé.
#include "lcd.h"                   // Classe que gerencia o display LCD.

// Define a classe Biometria, que será responsável por gerenciar o sensor de impressão digital,
// o relé e o display LCD.
class Biometria {
  private:
    Adafruit_Fingerprint* sensorDigital;  // Ponteiro para o objeto que gerencia o sensor de impressão digital.
    Rele rele;                            // Objeto que gerencia o relé.
    LCD* lcd;                             // Ponteiro para o objeto que gerencia o display LCD.

  public:
    Biometria(HardwareSerial &serial, int pinoRele, LCD* lcdDisplay);  // Altere o tipo do parâmetro para LCD*
    bool cadastrarDigital(); 
    int verificarDigital();   
    bool atualizarDigital(int id);
    bool deletarDigital(int id);         
    bool inicializar();
    int getUltimoID();
    int proximaIdDisponivel();
};

#endif
