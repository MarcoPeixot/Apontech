#include "rele.h" // Inclui o cabeçalho da classe Rele

// Construtor que inicializa o pino do relé e o LCD
Rele::Rele(int pino, LCD* lcdDisplay) : pinoRele(pino), lcd(lcdDisplay) {
    pinMode(pinoRele, OUTPUT);       // Configura o pino do relé como saída
    digitalWrite(pinoRele, HIGH);   // Define o estado inicial do relé como "trancado" (desligado)
}

void Rele::destrancar() {
    lcd->clear();                   // Limpa o display LCD
    lcd->print("Porta destrancada!"); // Exibe mensagem no display
    digitalWrite(pinoRele, LOW);    // Ativa o relé (abre a porta)
}

void Rele::trancar() {
    digitalWrite(pinoRele, HIGH);   // Desativa o relé (tranca a porta)
    lcd->clear();                   // Limpa o display LCD
    lcd->print("Porta trancada");   // Exibe mensagem no display
}

void Rele::atualizar(unsigned long tempoDestrancado) {
    // Verifica se o tempo destrancado foi definido (diferente de 0) 
    // e se a duração destrancada foi excedida
    if (tempoDestrancado != 0 && (millis() - tempoDestrancado >= DURACAO_DESTRANCADO)) {
        digitalWrite(pinoRele, HIGH); // Tranca a porta automaticamente após o tempo limite
    }
}
