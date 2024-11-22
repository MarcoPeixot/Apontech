#include "teclado.h"

// Construtor da classe Teclado
Teclado::Teclado(byte* linhas, byte* colunas, char keys[4][4]) {
  teclado = new Keypad(makeKeymap(keys), linhas, colunas, 4, 4);
  senhaDigitada = "";
}

// Método para obter a tecla pressionada
char Teclado::obterTecla() {
  return teclado->getKey();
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

int Teclado::verificarTeclado(){
  
}