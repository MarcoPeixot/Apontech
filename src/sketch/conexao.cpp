#include "conexao.h"

Conexao::Conexao(const char *ssid, const char *password, const char *mqtt_broker, int mqtt_port,
                 const char *mqtt_username, const char *mqtt_password, const char *topico)
    : client(espClient), ssid(ssid), password(password), mqtt_broker(mqtt_broker), mqtt_port(mqtt_port),
      mqtt_username(mqtt_username), mqtt_password(mqtt_password), topico(topico) {
    retryMillis = 0;
    retryCount = 0;
    offlineMode = false;
    client.setServer(mqtt_broker, mqtt_port);
}

void Conexao::conectarWiFi() {
    Serial.println("Conectando ao Wi-Fi...");
    WiFi.begin(ssid, password);
    unsigned long startAttempt = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
        delay(500);
        Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWi-Fi conectado!");
    } else {
        Serial.println("\nFalha ao conectar ao Wi-Fi.");
        retryCount++;
    }
}

void Conexao::conectarMQTT() {
    if (!client.connected()) {
        String client_id = "apontech-client-";
        client_id += String(WiFi.macAddress());

        Serial.printf("Tentando conectar ao MQTT como %s...\n", client_id.c_str());

        if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
            Serial.println("Conectado ao MQTT broker.");
            client.publish(topico, "Dispositivo Apontech conectado!");
            client.subscribe(topico);
            offlineMode = false;
        } else {
            Serial.println("Falha ao conectar ao MQTT broker.");
            retryCount++;
        }
    }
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
