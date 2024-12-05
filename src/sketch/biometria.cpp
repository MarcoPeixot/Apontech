#include "biometria.h"
#include <Arduino.h>

// Construtor da classe Biometria.
// Inicializa o sensor de impressão digital, o relé e o display LCD.
Biometria::Biometria(HardwareSerial &serial, int pinoRele, LCD* lcdDisplay) 
    : rele(pinoRele, lcdDisplay), lcd(lcdDisplay) {  // Inicializa o LCD
    sensorDigital = new Adafruit_Fingerprint(&serial); // Cria instância do sensor de digitais
    sensorDigital->begin(57600); // Configura a velocidade de comunicação serial
}

// Função para inicializar o sensor de digitais.
// Verifica se o sensor está funcional através da senha.
bool Biometria::inicializar() {
  if (sensorDigital->verifyPassword()) { // Testa conexão com o sensor
    Serial.println("Sensor de impressão digital encontrado!");
    return true;
  } else {
    Serial.println("Sensor de impressão digital não encontrado :(");
    return false;
  }
}

// Função para cadastrar uma nova digital no sensor.
bool Biometria::cadastrarDigital(int id) {
  // Verifica se o ID está dentro do intervalo válido (1 a 240)
  if (id < 1 || id > 240) {
    Serial.println("ID inválido. Use um número entre 1 e 240.");
    return false;
  }
  
  Serial.print("Cadastrando ID #");
  Serial.println(id);

  int p = -1;
  Serial.println("Posicione o dedo no sensor...");
  unsigned long tempoInicio = millis(); // Marca o tempo inicial

  // Aguarda a leitura da primeira imagem da digital
  while (p != FINGERPRINT_OK) {
    p = sensorDigital->getImage(); // Captura a imagem do dedo
    if (p == FINGERPRINT_NOFINGER) { // Verifica se nenhum dedo foi detectado
      if (millis() - tempoInicio >= 100) { // Atualiza status a cada 100ms
        Serial.print(".");
        tempoInicio = millis(); // Reinicia o tempo
      }
    } else if (p == FINGERPRINT_OK) { // Imagem capturada com sucesso
      Serial.println("Imagem capturada!");
    } else { // Erro na captura da imagem
      Serial.println("Erro ao capturar imagem.");
      return false;
    }
  }

  // Converte a imagem para um modelo interno
  p = sensorDigital->image2Tz(1);
  if (p != FINGERPRINT_OK) {
    Serial.println("Erro ao converter imagem.");
    return false;
  }

  Serial.println("Remova o dedo e coloque novamente para confirmação");
  tempoInicio = millis();

  // Aguarda que o dedo seja removido
  while (p != FINGERPRINT_NOFINGER) {
    p = sensorDigital->getImage();
    if (millis() - tempoInicio >= 2000) { // Timeout de 2 segundos
      Serial.println("Erro: dedo não removido a tempo.");
      return false;
    }
  }

  Serial.println("Reposicione o dedo...");
  p = -1;
  tempoInicio = millis();

  // Aguarda a leitura da segunda imagem da digital
  while (p != FINGERPRINT_OK) {
    p = sensorDigital->getImage();
    if (p == FINGERPRINT_NOFINGER) {
      if (millis() - tempoInicio >= 100) {
        Serial.print(".");
        tempoInicio = millis();
      }
    } else if (p == FINGERPRINT_OK) {
      Serial.println("Imagem capturada!");
    } else {
      Serial.println("Erro ao capturar imagem.");
      return false;
    }
  }

  // Converte a segunda imagem
  p = sensorDigital->image2Tz(2);
  if (p != FINGERPRINT_OK) {
    Serial.println("Erro ao converter imagem.");
    return false;
  }

  // Cria o modelo a partir das duas imagens capturadas
  p = sensorDigital->createModel();
  if (p != FINGERPRINT_OK) {
    Serial.println("Erro ao criar modelo.");
    return false;
  }

  // Armazena o modelo no sensor usando o ID especificado
  p = sensorDigital->storeModel(id);
  if (p == FINGERPRINT_OK) {
    Serial.println("Digital cadastrada com sucesso!");
    return true;
  } else {
    Serial.println("Erro ao armazenar digital.");
    return false;
  }
}

// Função para verificar se há alguma digital sendo capturada pelo sensor
int Biometria::verificarDigital() {
  int p = sensorDigital->getImage();
  if (p == FINGERPRINT_NOFINGER) {
    return -1; // Nenhuma digital detectada
  } else {
    return 1;
  }
}

// Função para verificar se uma digital está cadastrada
int Biometria::verificarDigitalCadastrada() {
  int p = sensorDigital->getImage();
  if (p == FINGERPRINT_OK) {
    if (sensorDigital->image2Tz() == FINGERPRINT_OK) {
      if (sensorDigital->fingerFastSearch() == FINGERPRINT_OK) {
        Serial.print("Digital reconhecida! ID: ");
        Serial.println(sensorDigital->fingerID);
        return sensorDigital->fingerID;
      } else {
        Serial.println("Digital não reconhecida.");
      }
    } else {
      Serial.println("Erro ao processar imagem.");
    }
  } else {
    Serial.println("Erro ao capturar imagem.");
  }
  return -1;
}

// Função para atualizar uma digital existente
bool Biometria::atualizarDigital(int id) {
  Serial.print("Atualizando digital para ID #");
  Serial.println(id);

  // Remove a digital existente e cadastra novamente
  if (deletarDigital(id)) {
    return cadastrarDigital(id); // Recadastra o ID
  } else {
    Serial.println("Falha ao atualizar digital.");
    return false;
  }
}

// Função para deletar uma digital usando o ID
bool Biometria::deletarDigital(int id) {
  int p = sensorDigital->deleteModel(id);
  if (p == FINGERPRINT_OK) {
    Serial.print("Digital com ID #");
    Serial.print(id);
    Serial.println(" deletada com sucesso.");
    return true;
  } else {
    Serial.print("Erro ao deletar a digital com ID #");
    Serial.println(id);
    return false;
  }
}
