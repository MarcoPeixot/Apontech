#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "rele.h"

#define PINO_RELE 14

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Endereço I2C do LCD, 16 colunas e 2 linhas
Rele rele(PINO_RELE, &lcd);  // Instância do relé com LCD

const byte LINHAS = 4;
const byte COLUNAS = 4;
char teclas[LINHAS][COLUNAS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Defina os pinos do ESP32 que serão conectados ao teclado
byte pinosLinhas[LINHAS] = {18, 5, 17, 16};
byte pinosColunas[COLUNAS] = {4, 0, 2, 15};

Keypad teclado = Keypad(makeKeymap(teclas), pinosLinhas, pinosColunas, LINHAS, COLUNAS);

// Configurações de senha
String senhaCorreta = "1234";
String senhaDigitada = "";

// Função para verificar a senha
void verificarSenha() {
  if (senhaDigitada == senhaCorreta) {
    rele.destrancar();
  } else {
    lcd.clear();
    lcd.print("Senha incorreta");
    delay(2000);
    lcd.clear();
  }
  senhaDigitada = "";  // Reinicia a senha após tentativa
}

// Função para exibir a senha enquanto é digitada
void atualizarDisplay() {
  lcd.clear();
  lcd.print("Digite a senha:");
  lcd.setCursor(0, 1);
  for (int i = 0; i < senhaDigitada.length(); i++) {
    lcd.print('*');  // Exibe '*' para cada caractere digitado
  }
}

void setup() {
  // Configuração inicial
  lcd.init();
  lcd.backlight();
  lcd.print("Tranca Eletronica");
  delay(2000);
  rele.trancar();  // Tranca a porta ao iniciar o sistema
}

void loop() {
  char tecla = teclado.getKey();  // Verifica a tecla pressionada
  if (tecla) {
    if (tecla == '#') {  // '#' como tecla de confirmação
      verificarSenha();
    } else if (tecla == '*') {  // '*' para apagar a última entrada
      if (senhaDigitada.length() > 0) {
        senhaDigitada.remove(senhaDigitada.length() - 1);
      }
      atualizarDisplay();
    } else {
      senhaDigitada += tecla;  // Adiciona a tecla à senha
      atualizarDisplay();
    }
  }
}
