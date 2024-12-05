#include "rele.h"

// Construtor que inicializa o pino do relé e o LCD
Rele::Rele(int pino, LCD* lcdDisplay) : pinoRele(pino), lcd(lcdDisplay) {
  pinMode(pinoRele, OUTPUT);
  digitalWrite(pinoRele, HIGH);
}

void Rele::destrancar() {
  lcd->clear();
  lcd->print("Acesso concedido");
  digitalWrite(pinoRele, LOW);
}

void Rele::trancar() {
  digitalWrite(pinoRele, HIGH);
}

void Rele::atualizar(unsigned long tempoDestrancado) {
  if (millis() - tempoDestrancado >= DURACAO_DESTRANCADO) {
    trancar();
  }
}
