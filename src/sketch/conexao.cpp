#include "conexao.h"

void callbackMQTT(char* topic, byte* payload, unsigned int length) {
    Serial.print("Mensagem recebida no tópico: ");
    Serial.println(topic);

    Serial.print("Mensagem: ");
    for (int i = 0; i < length; i++) {
        Serial.print((char)payload[i]);
    }
    Serial.println();
}

Conexao::Conexao(const char *ssid, const char *password, const char *mqtt_broker, int mqtt_port,
                 const char *mqtt_username, const char *mqtt_password, const char *topico)
    : client(espClient), ssid(ssid), password(password), mqtt_broker(mqtt_broker), mqtt_port(mqtt_port),
      mqtt_username(mqtt_username), mqtt_password(mqtt_password), topico(topico) {
    retryMillis = 0;
    retryCount = 0;
    offlineMode = false;
    espClient.setInsecure();
}

void Conexao::conectarWiFi() {
    Serial.print("Conectando ao WiFi...");
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
    }

    Serial.println("\nWiFi conectado!");
    Serial.print("Endereço IP: ");
    Serial.println(WiFi.localIP());
}

void Conexao::conectarMQTT() {
    client.setServer(mqtt_broker, mqtt_port);
    client.setCallback(callbackMQTT);

    while (!client.connected()) {
        Serial.println("Conectando ao MQTT Broker...");

        if (client.connect("ESP32Client", mqtt_username, mqtt_password)) {
            Serial.println("Conectado ao MQTT Broker!");
        } else {
            Serial.print("Falha na conexão. Estado: ");
            Serial.println(client.state());
            delay(2000);
        }
    }

    // Subscribing aos tópicos
    client.subscribe(topico);
}

void Conexao::enviarAcessoMQTT(const String &id, const String &tipoDeAcesso) {
    if (client.connected()) {
        StaticJsonDocument<200> doc;
        JsonObject data = doc.createNestedObject("data");
        data["id"] = id;
        data["tipoDeAcesso"] = tipoDeAcesso;

        String jsonString;
        serializeJson(doc, jsonString);
        client.publish(topico, jsonString.c_str());
        Serial.println("Mensagem enviada: " + jsonString);
    } else {
        Serial.println("MQTT não conectado. Mensagem não enviada.");
    }
}

void Conexao::reconectar() {
    if ((millis() - retryMillis >= intervalRetry) || (offlineMode && millis() - retryMillis >= intervalOffline)) {
        retryMillis = millis();

        if (WiFi.status() != WL_CONNECTED) {
            Serial.println("Wi-Fi desconectado. Tentando reconectar...");
            conectarWiFi();
        }

        if (!client.connected()) {
            Serial.println("MQTT desconectado. Tentando reconectar...");
            conectarMQTT();
        } else {
            retryCount = 0;
        }
    }

    if (retryCount >= retryMax) {
        offlineMode = true;
        Serial.println("Modo offline ativado após múltiplas tentativas falhas.");
    }

    if (client.connected()) {
        client.loop();
    }
}


