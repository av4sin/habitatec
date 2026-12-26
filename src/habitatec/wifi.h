#ifndef WIFI_H
#define WIFI_H

#include <Arduino.h>
#include <WiFi.h>

static unsigned long wifiInicio = 0; //tiempo desde el intento de conexion
static bool wifiFinalizado = false;
static bool wifiUsandoAP = false;

//Inicializar WiFi
void wifiInit(const char* ssid, const char* password) {
    Serial.println("\nIniciando WiFi...");

    #if ENABLE_BOARD_LED
      pinMode(BOARD_LED_PIN, OUTPUT);
      digitalWrite(BOARD_LED_PIN, LOW);
    #endif

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    wifiInicio = millis();
}

//Crear punto de acceso
void wifiCrearAP() {
    Serial.println("\nNo se pudo conectar a la red WiFi.");
    Serial.println("Creando punto de acceso...");

    WiFi.disconnect();
    WiFi.mode(WIFI_AP);

    if (WiFi.softAP(AP_SSID, AP_PASSWORD)) {
        wifiUsandoAP = true;
        wifiFinalizado = true;

        Serial.println("Punto de acceso iniciado.");
        Serial.print("SSID: ");
        Serial.println(AP_SSID);

        Serial.print("Contrasena: ");
        Serial.println(AP_PASSWORD);

        Serial.print("Direccion IP: ");
        Serial.println(WiFi.softAPIP());
    } else {
        Serial.println("Error creando el punto de acceso.");
    }
}

//Actualizar estado WiFi
void wifiActualizar() {
    if (wifiFinalizado) return;

    if (WiFi.status() == WL_CONNECTED) {
        wifiFinalizado = true;

        #if ENABLE_BOARD_LED
            digitalWrite(BOARD_LED_PIN, HIGH);
        #endif

        Serial.println("\nConectado a WiFi.");

        Serial.print("Red: ");
        Serial.println(WiFi.SSID());

        Serial.print("Direccion IP: ");
        Serial.println(WiFi.localIP());

        return;
    }

    if (millis() - wifiInicio >= WIFI_TIMEOUT) {
        wifiCrearAP();
    }
}

//Consultar conexión
bool wifiConectado() {
    return WiFi.status() == WL_CONNECTED;
}

//Consultar si está funcionando como AP
bool wifiEsAP() {
    return wifiUsandoAP;
}

#endif
