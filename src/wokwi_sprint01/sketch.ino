// Inclusão de bibliotecas necessárias para utilizar o displays de LCD.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inicialização de um objeto lcd da classe LiquidCrystal_I2C, que representa o display LCD que será controlado.
LiquidCrystal_I2C lcd(0x27, 16, 2); // Altere o endereço se necessário

// Definição dos pinos dos botões e LEDs
const int button1Pin = 18; // Representa a coleta da biometria de um colaborador
const int button2Pin = 19; // Representa a coleta da biometria de um aluno
const int button3Pin = 17;  // Representa a coleta de uma biometria não cadastrada
const int button4Pin = 33; // Representa o botão de destravamento da porta 
const int led1Pin = 23; // Representa que a biometria de um colaborador foi lida
const int led2Pin = 5; // Representa que a biometria de um caluno foi lida
const int led3Pin = 4; // Representa que uma biometria não cadastarda foi lida
const int led4Pin = 2; // Representa que a porta foi destravada
const int led5Pin = 15; // Representa que uma notificação para abrir a porta foi enviada a um colaborador

// Armazenamento do último estado do botão, iniciando-o como LOW
bool lastButtonState1 = LOW;
bool lastButtonState2 = LOW;
bool lastButtonState3 = LOW;
bool lastButtonState4 = LOW;

// Variáveis para debounce e controle de tempo
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long lastDebounceTime3 = 0;
unsigned long lastDebounceTime4 = 0;
const unsigned long debounceDelay = 50; // 50 ms

// Timer para apagar a tela do LCD e dos LEDs
unsigned long lastInteractionTime = 0;
const unsigned long screenTimeout = 2000; // 2 segundos para LCD e LEDs
bool lcdLigado = false; // Variável para controlar o estado do LCD

// Mensagens a serem exibidas
const char* messages[4][2] = {
  {"Colaborador ", "Bem-vindo!"},
  {"Aluno ", "Aguarde!"},
  {"Digital não", "reconhecida"},
  {"Aluno", "Acesso liberado"}
};

// Classe para gerenciar LEDs
class GerenciadorDeLED {
  public:
    int ledPin;
    int ledState;
    unsigned long ledOnTime;

    // Construtor da classe
    GerenciadorDeLED(int pin) {
      ledPin = pin;
      ledState = LOW;
      ledOnTime = 0;
      pinMode(ledPin, OUTPUT);
    }

    // Método para acender o LED e controlar seu estado
    void ligarLED() {
      ledState = HIGH;
      ledOnTime = millis(); // Armazena o tempo de início
      digitalWrite(ledPin, ledState); // Liga o LED
    }

    // Método para desligar o LED
    void desligarLED() {
      ledState = LOW;
      digitalWrite(ledPin, ledState); // Desliga o LED
    }

    // Método para verificar o tempo e desligar o LED após o intervalo definido
    void atualizarLED() {
      if (ledState == HIGH && millis() - ledOnTime >= screenTimeout) { // 2 segundos
        desligarLED(); // Desliga o LED após o tempo
      }
    }
};

// Instâncias da classe para os LEDs
GerenciadorDeLED led1Gerenciador(led1Pin);
GerenciadorDeLED led2Gerenciador(led2Pin);
GerenciadorDeLED led3Gerenciador(led3Pin);
GerenciadorDeLED led4Gerenciador(led4Pin);
GerenciadorDeLED led5Gerenciador(led5Pin);

// Função para verificar os botões que representam o leitor biométrico
void verificarBotao(int buttonState, bool &lastButtonState, unsigned long currentTime, int i, unsigned long &lastDebounceTime, GerenciadorDeLED &led, GerenciadorDeLED &outroLed1, GerenciadorDeLED &outroLed2, int buttonPin, bool openDoor, bool ringDoorbell) {
  // Detecta mudança no estado do botão
  if (buttonState != lastButtonState) {
    lastDebounceTime = currentTime; // Reinicia o temporizador de debounce
  }

  // Verifica se o debounce foi suficiente para uma mudança estável
  if ((currentTime - lastDebounceTime) > debounceDelay && digitalRead(buttonPin) == HIGH) {
      // Desligar os outros LEDs
      outroLed1.desligarLED();
      outroLed2.desligarLED();

      // Exibir mensagem no LCD
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(messages[i][0]);
      lcd.setCursor(0, 1);
      lcd.print(messages[i][1]);
      Serial.print("Botão ");
      Serial.print(i + 1);
      Serial.println(" pressionado, Mensagem exibida");

      // Acende o LED correspondente
      led.ligarLED();
      lastInteractionTime = currentTime;
      lcdLigado = true; // Marca o LCD como ligado

      if (openDoor){ // Abre a porta caso tenha sido um funcionário (acende o led 4)
        led4Gerenciador.ligarLED();
      } else if (ringDoorbell){ // Toca a campainha caso tenha sido um aluno (acende o led 5)
        led5Gerenciador.ligarLED();
      }
  }

  // Atualiza o último estado do botão
  lastButtonState = buttonState;
}

// Função para verificar o botão de abertura da porta
void verificarCampainha(int buttonState, bool &lastButtonState, unsigned long currentTime, int i, unsigned long &lastDebounceTime, GerenciadorDeLED &led, int buttonPin) {
  // Detecta mudança no estado do botão
  if (buttonState != lastButtonState) {
    lastDebounceTime = currentTime; // Reinicia o temporizador de debounce
  }

  // Verifica se o debounce foi suficiente para uma mudança estável
  if ((currentTime - lastDebounceTime) > debounceDelay && digitalRead(buttonPin) == HIGH) {
      // Desligar o LED
      led.desligarLED();

      // Exibir mensagem no LCD
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(messages[i][0]);
      lcd.setCursor(0, 1);
      lcd.print(messages[i][1]);
      Serial.print("Botão ");
      Serial.print(i + 1);
      Serial.println(" pressionado, Mensagem exibida");

      // Acende o LED correspondente
      led4Gerenciador.ligarLED();
      lastInteractionTime = currentTime;
      lcdLigado = true; // Marca o LCD como ligado
  }

  // Atualiza o último estado do botão
  lastButtonState = buttonState;
}

void setup() {
  // Inicializa a comunicação serial com uma taxa de transmissão de 9600 bits por segundo.
  Serial.begin(9600);

  // Configuração do LCD
  lcd.init();
  lcd.backlight();

  // Definir os pinos dos botões como entrada (sem pull-up)
  pinMode(button1Pin, INPUT);
  pinMode(button2Pin, INPUT);
  pinMode(button3Pin, INPUT);
  pinMode(button4Pin, INPUT);
}

void loop() {
  // Armazena o estado lido do botão em variáveis
  int button1State = digitalRead(button1Pin);
  int button2State = digitalRead(button2Pin);
  int button3State = digitalRead(button3Pin);
  int button4State = digitalRead(button4Pin);

  // Define uma variável e a inicializa com o número de milissegundos desde o início da execução do programa.
  unsigned long currentTime = millis();

  // Verificação dos botões e acionamento dos LEDs correspondentes
  verificarBotao(button1State, lastButtonState1, currentTime, 0, lastDebounceTime1, led1Gerenciador, led2Gerenciador, led3Gerenciador, button1Pin, true, false);
  verificarBotao(button2State, lastButtonState2, currentTime, 1, lastDebounceTime2, led2Gerenciador, led1Gerenciador, led3Gerenciador, button2Pin, false, true);
  verificarBotao(button3State, lastButtonState3, currentTime, 2, lastDebounceTime3, led3Gerenciador, led1Gerenciador, led2Gerenciador, button3Pin, false, false);
  verificarCampainha(button4State, lastButtonState4, currentTime, 3, lastDebounceTime4, led5Gerenciador, button4Pin);

  // Atualizar o estado dos LEDs
  led1Gerenciador.atualizarLED();
  led2Gerenciador.atualizarLED();
  led3Gerenciador.atualizarLED();
  led4Gerenciador.atualizarLED();

  // Apaga a tela após o timeout
  if (lcdLigado && currentTime - lastInteractionTime > screenTimeout) {
    lcd.clear(); // Limpa a tela após 2 segundos
    lcdLigado = false; // Marca o LCD como desligado
  }
}
