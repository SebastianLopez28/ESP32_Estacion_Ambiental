#ifndef CONFIG_H
#define CONFIG_H

// ----------------------------------------------------------------
// WiFi
// ----------------------------------------------------------------
#define WIFI_SSID     "CLAUDIA-5G"
#define WIFI_PASSWORD "22030412"

#define TS_SERVER          "http://api.thingspeak.com/update"
#define THINGSPEAK_API_KEY "7QFURZS73Z0WF8GP"
// ----------------------------------------------------------------
// Pines de hardware
// ----------------------------------------------------------------
#define LDR_PIN     34   // LDR        — entrada analógica (solo input)
#define DHT_PIN      4   // DHT22      — entrada digital
#define LED_PIN      2   // LED        — salida digital
#define BUTTON_PIN  15   // Botón      — entrada digital con pull-up interno

// ----------------------------------------------------------------
// General
// ----------------------------------------------------------------
#define SERIAL_BAUDRATE 115200

#endif
