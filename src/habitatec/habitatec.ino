// ============================================================
// HABITATEC
// BLE sensor hub diseñado para funcionar en un esp 32
// Testeado con un seed-xiao
// Versión 3.0
// Autor: Av4sin (https://github.com/av4sin)
// Licencia: ver fichero adjunto
// ============================================================

#include "leds.h"
#include "memory.h"
#include "ir.h"
#include "sensors.h"
#include "wifi.h"
#include "luminosity.h"
#include "server.h"
#include "mqtt.h"

// Credenciales WiFi
const char* WIFI_SSID = "SSID";
const char* WIFI_PASSWORD = "CONTRA";

void setup() {
    ledsInit();
    
    Serial.begin(115200);

    memoryInit();
    irInit();
    
    sensorInit();

    wifiInit(WIFI_SSID, WIFI_PASSWORD);

    luminosidadInit();

    serverInit();

    mqttInit();
}
void loop() {
    //modoCambioGradual(50, 1);

    //modoRespiracion(0, 0, 255, 50, 1);

    //modoStrobe(255, 255, 255, 200);
    
    //modoArcoiris(20);

    //modoAleatorio(1000, 255);

    irLeer();
    irActualizar();  
        
    sensorActualizar();

    wifiActualizar();

    luminosidadActualizar();

    serverActualizar();

    mqttActualizar();
}
