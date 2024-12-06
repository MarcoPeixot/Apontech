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

void Teclado::start() {
  Wire.begin();
  Wire.setClock(400000);
  if (!keyPad.begin()) {
    Serial.println("\nERROR: cannot communicate to keypad.\nPlease reboot.\n");
    while (1);
  };
  keyPad.loadKeyMap("123A456B789C*0#DNF");
}

bool Teclado::foiClicado() {
  if (keyPad.isPressed()) {
    return 1;
  } else {
    return 0;
  }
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

int Teclado::verificarTeclado() {
  if (!keyPad.begin()) {
    Serial.println("\nERROR: cannot communicate to keypad.\nPlease reboot.\n");
    return -1; // Indicate an error
  }
  return 0; // Indicate success
}