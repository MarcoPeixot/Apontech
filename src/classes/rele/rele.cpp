#include "rele.h"

// Construtor que inicializa o pino do relé e o LCD
Rele::Rele(int pino, LiquidCrystal_I2C* lcdDisplay) {
  pinoRele = pino;
  lcd = lcdDisplay;
  pinMode(pinoRele, OUTPUT);
  digitalWrite(pinoRele, HIGH);  // Inicia com o relé trancado
  tempoDestrancado = 0;          // Inicializa sem tempo de destrancamento
}

// Método para destrancar a porta
void Rele::destrancar() {
  lcd->clear();
  lcd->print("Porta destrancada!");
  digitalWrite(pinoRele, LOW);  // Ativa o relé (destranca)
  tempoDestrancado = millis();  // Marca o tempo em que foi destrancado
}

// Método para trancar a porta
void Rele::trancar() {
  digitalWrite(pinoRele, HIGH);  // Desativa o relé (tranca)
  lcd->clear();
  lcd->print("Porta trancada");
  tempoDestrancado = 0;          // Reseta o tempo de destrancamento
}

// Método para atualizar o estado do relé com base no tempo
void Rele::atualizar() {
  if (tempoDestrancado != 0 && (millis() - tempoDestrancado >= DURACAO_DESTRANCADO)) {
    trancar();  // Tranca a porta após a duração de destrancamento
  }
}
