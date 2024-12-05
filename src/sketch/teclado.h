#ifndef TECLADO_H
#define TECLADO_H

#include <Arduino.h> // Biblioteca padrão do Arduino para funcionalidades básicas
#include <Keypad.h>  // Biblioteca para manipulação de teclados matriciais

// Definição da classe Teclado
class Teclado {
  private:
    Keypad* teclado;       // Ponteiro para o objeto Keypad, usado para interação com o teclado matricial
    String senhaDigitada;  // Armazena a sequência de teclas digitadas pelo usuário

  public:
    // Construtor
    Teclado(byte* linhas, byte* colunas, char keys[4][4]);
    // Inicializa o objeto Teclado com a configuração das linhas, colunas e mapeamento de teclas do teclado matricial

    // Métodos Públicos
    char obterTecla();                 // Retorna a tecla pressionada no momento
    void adicionarTecla(char tecla);   // Adiciona a tecla pressionada à sequência de senha
    void apagarUltimaTecla();          // Remove a última tecla da sequência digitada
    String getSenhaDigitada();         // Retorna a senha digitada até o momento
    void limparSenha();                // Limpa a senha armazenada
    int verificarTeclado();            // Retorna o estado do teclado (ex.: tecla pressionada ou não)
};

#endif // Finaliza a inclusão condicional para evitar múltiplas definições
