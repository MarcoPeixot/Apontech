#ifndef GOOGLE_SHEETS_H
#define GOOGLE_SHEETS_H

// Inclui as bibliotecas necessárias para conexão WiFi e requisições HTTP.
#include <WiFi.h>
#include <HTTPClient.h>

// Declaração da classe GoogleSheets
class GoogleSheets {
public:
    // Construtor da classe, que recebe a URL do script do Google Apps Script como parâmetro.
    GoogleSheets(const char* url);

    // Método público para enviar dados ao Google Sheets.
    // Parâmetros:
    // - tipoAcesso: Define o tipo de acesso (exemplo: "entrada" ou "saída").
    // - id: Identificador que será enviado ao Google Sheets.
    void enviarDados(String tipoAcesso, String id);

private:
    // URL do script do Google Apps Script que processará os dados enviados.
    String scriptURL;
};

#endif // Termina a definição de GOOGLE_SHEETS_H
