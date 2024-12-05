#ifndef RELE_H
#define RELE_H

#include <Arduino.h> // Biblioteca essencial para o uso de funcionalidades do Arduino
#include "lcd.h"     // Inclui o cabeçalho da classe LCD, necessária para exibir mensagens no display

// Definição da classe Rele, responsável pelo controle de um relé e interação com um display LCD
class Rele {
  private:
    int pinoRele;                  // Armazena o número do pino conectado ao relé
    LCD* lcd;                      // Ponteiro para o objeto LCD, usado para exibir mensagens
    unsigned long tempoDestrancado; // Armazena o tempo em que a porta foi destrancada
    const unsigned long DURACAO_DESTRANCADO = 5000; // Tempo máximo (em milissegundos) que a porta pode permanecer destrancada

  public:
    // Construtor da classe
    Rele(int pino, LCD* lcdDisplay); // Inicializa o relé com o pino e o objeto LCD fornecidos

    // Métodos públicos
    void destrancar(); // Destranca a porta e exibe mensagem no LCD
    void trancar();    // Tranca a porta e exibe mensagem no LCD
    void atualizar(unsigned long tempoDestrancado); // Verifica o tempo destrancado e tranca automaticamente se necessário
};

#endif // Finaliza a inclusão condicional para evitar múltiplas inclusões da definição
