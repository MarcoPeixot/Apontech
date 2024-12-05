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
    // Construtor da classe, que inicializa o sensor biométrico, o relé e o LCD.
    Biometria(HardwareSerial &serial, int pinoRele, LCD* lcdDisplay);

    // Métodos para operar o sensor de impressão digital:
    bool cadastrarDigital(int id);       // Cadastra uma nova impressão digital no sensor.
    int verificarDigital();              // Verifica se há uma digital presente no sensor.
    int verificarDigitalCadastrada();    // Verifica se a digital presente já foi cadastrada.
    bool atualizarDigital(int id);       // Atualiza uma digital já existente.
    bool deletarDigital(int id);         // Deleta uma digital cadastrada pelo ID.
    bool inicializar();                  // Inicializa o sensor e verifica se ele está funcionando corretamente.

    // Método para obter o último ID cadastrado (não implementado no código fornecido, mas declarado aqui).
    int getUltimoID();
};

#endif
