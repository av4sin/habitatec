#ifndef WIFI_H
#define WIFI_H

#include <Arduino.h>
#include <WiFi.h>

//RED WIFI PRINCIPAL
#define WIFI_SSID "TU_WIFI"
#define WIFI_PASSWORD "TU_PASSWORD"

//PUNTO DE ACCESO POR DEFECTO
#define AP_SSID "HabitaTec"
#define AP_PASSWORD "habitatec123"

//Tiempo máximo de espera de conexión
#define WIFI_TIMEOUT 30000 //30 segundos 

static unsigned long wifiInicio = 0; //tiempo desde el intento de conexion
static bool wifiFinalizado = false;
static bool wifiUsandoAP = false;

//Inicializar WiFi
void wifiInit() {
    Serial.println("\nIniciando WiFi...");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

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
