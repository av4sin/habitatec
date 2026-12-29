#ifndef CONFIG_H
#define CONFIG_H

// CONFIGURACIÓN GENERAL DEL PROYECTO

// -------------------- WiFi --------------------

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

#define LED_BLANCO_PIN D6


// -------------------- MQTT --------------------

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
#define SENSOR_INTERVAL 30000
#define LUMINOSITY_INTERVAL 500

// Infrarrojos
#define IR_REPEAT_INTERVAL 120

// MQTT
#define MQTT_PUBLISH_INTERVAL 30000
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

// Led blanco
#define LED_BLANCO_PWM_FREQ 5000
#define LED_BLANCO_PWM_RES 8

#endif