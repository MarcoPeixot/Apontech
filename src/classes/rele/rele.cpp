#include "rele.h"

// Construtor que inicializa o pino do relé e o LCD
Rele::Rele(int pino, LiquidCrystal_I2C* lcdDisplay) {
  pinoRele = pino;
  lcd = lcdDisplay;
  pinMode(pinoRele, OUTPUT);
  digitalWrite(pinoRele, HIGH);  // Inicia com o relé trancado
}

// Método para destrancar a porta
void Rele::destrancar() {
  lcd->clear();
  lcd->print("Porta destrancada!");
  digitalWrite(pinoRele, LOW);  // Ativa o relé (destranca)
  delay(5000);  // Mantém a porta destrancada por 5 segundos
  trancar();  // Tranca novamente após o tempo
}

// Método para trancar a porta
void Rele::trancar() {
  digitalWrite(pinoRele, HIGH);  // Desativa o relé (tranca)
  lcd->clear();
  lcd->print("Porta trancada");
}
