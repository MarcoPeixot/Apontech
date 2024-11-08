#ifndef BIOMETRIA_H
#define BIOMETRIA_H

#include <Adafruit_Fingerprint.h>
#include <HardwareSerial.h>
#include "rele.h"  // Inclua o cabeçalho de Rele aqui


class Biometria {
  private:
    Adafruit_Fingerprint* sensorDigital;

    Rele rele;

  public:

    // Construtor que inicializa o sensor de impressão digital
    Biometria(HardwareSerial &serial, int pinoRele, LiquidCrystal_I2C* lcdDisplay);

    // Create: Cadastra uma nova digital
    bool cadastrarDigital(int id); 

    // Read: Verifica a digital e retorna o ID
    int verificarDigital();      

    // Update: Atualiza uma digital existente
    bool atualizarDigital(int id);

    // Delete: Remove uma digital existente
    bool deletarDigital(int id);         
  
    bool inicializar(); // Declaração do método para inicializar o sensor


    // Retorna o ID da última digital verificada com sucesso
    int getUltimoID();
};

#endif
