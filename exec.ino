#include <SPI.h>
#include <DHT.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

// ===== CONFIG WiFi =====
const char* ssid = "name_ssid_wifi";
const char* password = "";

// ===== CONFIG DHT =====
#define DHTPIN 5       // GPIO5 (D1 no NodeMCU)
#define DHTTYPE DHT11  // Tipo do sensor
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println("Iniciando...");

  // Inicializa DHT
  dht.begin();

  // Conecta WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Lê sensor
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Celsius

  // Verifica falha de leitura
  if (isnan(h) || isnan(t)) {
    Serial.println("Falha ao ler do DHT11!");
    delay(2000);
    return;
  }

  // Exibe no Serial
  Serial.print("Umidade: ");
  Serial.print(h);
  Serial.print("%  |  Temperatura: ");
  Serial.print(t);
  Serial.println(" °C");

  // Envia para o servidor se conectado
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    // Monta URL
    String serverName = "http://10.211.212.218:5002/temperatura?temp=" + String(t, 0) + "&umidade=" + String(h, 0);

    Serial.println("Enviando: " + serverName);

    http.begin(client, serverName);
    int httpCode = http.GET();

    // Verifica resposta
    if (httpCode > 0) {
      Serial.printf("HTTP Code: %d\n", httpCode);
      String payload = http.getString();
      Serial.println("Resposta: " + payload);
    } else {
      Serial.print("Erro na requisição: ");
      Serial.println(http.errorToString(httpCode));
    }

    http.end();
  } else {
    Serial.println("WiFi desconectado. Tentando reconectar...");
    WiFi.begin(ssid, password);
  }

  delay(10000); // 10 segundos
}
