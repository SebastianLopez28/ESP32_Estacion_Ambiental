#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include "Config.h"

DHT dht(DHT_PIN, DHT22);

unsigned long ultimoEnvio = 0;
const long intervaloTS = 15000;  // 15 segundos entre envíos

// Detecta flanco descendente (pulsación) en el botón con debounce simple.
bool botonPresionado() {
  static bool estadoAnterior = HIGH;
  bool estadoActual = digitalRead(BUTTON_PIN);
  bool presionado = (estadoAnterior == HIGH && estadoActual == LOW);
  estadoAnterior = estadoActual;
  delay(20);  // debounce
  return presionado;
}

void parpadearLED(int veces) {
  for (int i = 0; i < veces; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
  }
}

void enviarAThingSpeak(int luz, float temp, float hum) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi desconectado, no se pudo enviar");
    return;
  }

  HTTPClient http;

  // field1 = LDR, field2 = temperatura, field3 = humedad
  String url = String(TS_SERVER)
             + "?api_key=" + THINGSPEAK_API_KEY
             + "&field1=" + String(luz)
             + "&field2=" + String(temp, 1)
             + "&field3=" + String(hum, 1);

  http.begin(url);
  int httpCode = http.GET();

  if (httpCode > 0) {
    Serial.println("ThingSpeak OK (HTTP " + String(httpCode) + ")");
    parpadearLED(2);  // 2 parpadeos = envío exitoso
  } else {
    Serial.println("Error al enviar a ThingSpeak: " + String(httpCode));
    parpadearLED(5);  // 5 parpadeos rápidos = error
  }

  http.end();
}

void setup() {
  Serial.begin(SERIAL_BAUDRATE);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // botón conecta GPIO15 a GND al presionar
  pinMode(LDR_PIN, INPUT);

  dht.begin();

  // Conectar WiFi — LED parpadea mientras espera
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Conectando WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, HIGH);
    delay(250);
    digitalWrite(LED_PIN, LOW);
    delay(250);
    Serial.print(".");
  }

  digitalWrite(LED_PIN, HIGH);  // LED encendido fijo = WiFi conectado
  Serial.println();
  Serial.println("WiFi conectado! IP: " + WiFi.localIP().toString());
}

void loop() {
  bool forzar = botonPresionado();

  if (forzar || (millis() - ultimoEnvio >= intervaloTS)) {
    ultimoEnvio = millis();

    int luz      = analogRead(LDR_PIN);
    float temp   = dht.readTemperature();
    float hum    = dht.readHumidity();

    if (isnan(temp) || isnan(hum)) {
      Serial.println("Error: no se pudo leer el DHT22");
      return;
    }

    Serial.printf("LDR: %4d | Temp: %.1f C | Hum: %.1f %%", luz, temp, hum);
    if (forzar) Serial.print(" [manual]");
    Serial.println();

    enviarAThingSpeak(luz, temp, hum);
  }
}
