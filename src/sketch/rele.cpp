#include "rele.h"

// Construtor que inicializa o pino do relé e o LCD
Rele::Rele(int pino, LCD* lcdDisplay) : pinoRele(pino), lcd(lcdDisplay) {
  pinMode(pinoRele, OUTPUT);
  digitalWrite(pinoRele, HIGH);
}

void Rele::destrancar() {
  lcd->clear();
  lcd->print("Porta destrancada!");
  digitalWrite(pinoRele, LOW);
}

void Rele::trancar() {
  digitalWrite(pinoRele, HIGH);
  lcd->clear();
  lcd->print("Porta trancada");
}

void Rele::atualizar(unsigned long tempoDestrancado) {
  if (tempoDestrancado != 0 && (millis() - tempoDestrancado >= DURACAO_DESTRANCADO)) {
    digitalWrite(pinoRele, HIGH);
  }
}
