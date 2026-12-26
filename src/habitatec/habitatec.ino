// ============================================================
// HABITATEC
// BLE sensor hub diseñado para funcionar en un esp 32
// Testeado con un seed-xiao
// Versión 3.0
// Autor: Av4sin (https://github.com/av4sin)
// Licencia: ver fichero adjunto
// ============================================================

// -------------------- WiFi --------------------

#define WIFI_SSID "SSID"
#define WIFI_PASSWORD "CONTRA"

//PUNTO DE ACCESO POR DEFECTO
#define AP_SSID "HabitaTec"
#define AP_PASSWORD "habitatec123"

//Tiempo máximo de espera de conexión
#define WIFI_TIMEOUT 30000 //30 segundos 


// -------------------- Hardware --------------------

//LEDs RGB
#define LED_R_PIN D0
#define LED_G_PIN D1
#define LED_B_PIN D2

//Receptor infrarrojo
#define IR_RECEIVER_PIN D3

//sensor de temperatura y humedad
#define DHT_DATA_PIN D4
#define DHT_SENSOR_TYPE DHT11

//Sensor de luminosidad
#define LDR_ANALOG_PIN D5

//Led de la placa
#define ENABLE_BOARD_LED true
#define BOARD_LED_PIN 21


// -------------------- MQTT --------------------

#define MQTT_SERVER "homeassistant" // IP de Home Assistant
#define MQTT_PORT 1883
#define MQTT_USER "usuario_mqtt"
#define MQTT_PASSWORD "contraseña_mqtt"

//Identificación del dispositivo
#define MQTT_DEVICE_ID "habitatec"
#define MQTT_DEVICE_NAME "HabitaTec"

//Tópicos
#define MQTT_SENSOR_TOPIC "habitatec/sensors"
#define MQTT_CONTROL_TOPIC "habitatec/control"
#define MQTT_AVAILABILITY "habitatec/status"

//Control leds
#define HA_LIGHT_CONFIG_TOPIC "homeassistant/light/habitatec/iluminacion/config"
#define MQTT_LIGHT_STATE_TOPIC "habitatec/light/state"

// -------------------- Temporizadores --------------------

// Sensores
#define SENSOR_INTERVAL 2000
#define LUMINOSITY_INTERVAL 500

// Infrarrojos
#define IR_REPEAT_INTERVAL 120

// MQTT
#define MQTT_PUBLISH_INTERVAL 5000
#define MQTT_RECONNECT_INTERVAL 5000


// -------------------- Efectos LED --------------------

// FADE
#define FADE_SPEED 10
#define FADE_INCREMENT 1

// ARCOIRIS
#define RAINBOW_SPEED 20

// STROBE
#define STROBE_SPEED 150

// FLASH
#define FLASH_SPEED 15
#define FLASH_INCREMENT 2


#include "leds.h"
#include "memory.h"
#include "ir.h"
#include "sensors.h"
#include "wifi.h"
#include "luminosity.h"
#include "server.h"
#include "mqtt.h"
#include "ha_control.h"

void setup() {
    Serial.begin(115200);

    memoryInit();

    irInit();

    luminosidadInit();

    ledsInit();
    
    sensorInit();

    wifiInit(WIFI_SSID, WIFI_PASSWORD);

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
