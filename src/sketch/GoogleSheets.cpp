#include "GoogleSheets.h"

// Construtor da classe GoogleSheets
// Inicializa a classe com a URL do script do Google Apps Script.
GoogleSheets::GoogleSheets(const char* url) : scriptURL(url) {}

// Método para enviar dados ao Google Sheets.
void GoogleSheets::enviarDados(String tipoAcesso, String id) {
    // Verifica se o WiFi está conectado.
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http; // Instancia o cliente HTTP.
        
        // Monta a URL com os parâmetros de acesso e ID.
        String url = scriptURL + "?acesso=" + tipoAcesso + "&id=" + id;
        
        // Inicia a conexão HTTP com a URL.
        http.begin(url.c_str());
        
        // Envia a solicitação GET ao Google Apps Script.
        int httpResponseCode = http.GET();

        // Verifica o código de resposta HTTP.
        if (httpResponseCode > 0) {
            Serial.println("Dados enviados ao Google Sheets!"); // Sucesso.
        } else {
            Serial.print("Erro ao enviar dados. Código: ");
            Serial.println(httpResponseCode); // Código do erro.
        }

        http.end(); // Encerra a conexão HTTP.
    } else {
        Serial.println("WiFi não está conectado."); // WiFi desconectado.
    }
}
