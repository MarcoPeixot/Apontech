#include "teclado.h"

// Construtor da classe Teclado
Teclado::Teclado() : keyPad(0x20) {  // Initialize keyPad with the correct address
  senhaDigitada = "";
}

// Método para obter a tecla pressionada
char Teclado::obterTecla() {
  if (keyPad.isPressed()) {
    return keyPad.getChar();
  } else {
    return '\0'; // Caractere nulo
  }
}

// Método de inicialização do teclado com I2C (compartilha pinos com LCD)
void Teclado::inicializar() {
  Wire.begin();
  Wire.setClock(400000); // Aumenta frequência do I2C databus
  if (!verificar()) {
    while (1); // Interrompe o código se a inicialização falhar (implementar caso de falha)
  }
  keyPad.loadKeyMap("123A456B789C*0#DNF"); // Define as teclas do teclado matricial 4x4
}

// Método para adicionar a tecla à senha digitada
void Teclado::adicionarTecla(char tecla) {
  senhaDigitada += tecla;
}

// Método para apagar a última tecla da senha digitada
void Teclado::apagarUltimaTecla() {
  if (senhaDigitada.length() > 0) {
    senhaDigitada.remove(senhaDigitada.length() - 1);
  }
}

// Método para retornar a senha digitada
String Teclado::getSenhaDigitada() {
  return senhaDigitada;
}

// Método para limpar a senha digitada
void Teclado::limparSenha() {
  senhaDigitada = "";
}

int Teclado::verificar() {
  if (!keyPad.begin()) {
    Serial.println("\nERRO: não foi possível comunicar com o teclado.");
    return -1; // Indica erro
  }
  return 0; // Indica sucesso
}