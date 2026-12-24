#ifndef MQTT_H
#define MQTT_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "sensor.h"
#include "luminosity.h"

//Configuración de MQTT
#define MQTT_SERVER "homeassistant"  // IP de Home Assistant
#define MQTT_PORT 1883
#define MQTT_USER "usuario_mqtt"
#define MQTT_PASSWORD "contraseña_mqtt"

#define MQTT_TOPIC "habitatec/sensors"

static WiFiClient mqttWifi;
static PubSubClient mqttClient(mqttWifi);

static unsigned long mqttUltimaPublicacion = 0;

//Inicializar MQTT
void mqttInit() {
    mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
}

//Mantener conexión MQTT
void mqttConectar() {

    if (WiFi.status() != WL_CONNECTED) return;
    if (mqttClient.connected()) return;

    static unsigned long ultimoIntento = 0;

    if (millis() - ultimoIntento < 5000) return;
    ultimoIntento = millis();

    Serial.print("Conectando a MQTT... ");

    if (mqttClient.connect("HabitaTec", MQTT_USER, MQTT_PASSWORD)) {
        Serial.println("conectado");
    } else {
        Serial.print("fallo: ");
        Serial.println(mqttClient.state());
    }
}

//Publicar mediciones
void mqttPublicar() {

    if (!mqttClient.connected()) return;

    if (millis() - mqttUltimaPublicacion < 5000) return;
    mqttUltimaPublicacion = millis();

    StaticJsonDocument<192> json;

    json["temperature"] = sensorGetTemperatura();
    json["humidity"] = sensorGetHumedad();
    json["luminosity"] = luminosidadGetPorcentaje();

    char mensaje[192];
    serializeJson(json, mensaje);

    mqttClient.publish(MQTT_TOPIC, mensaje);

    Serial.print("MQTT: ");
    Serial.println(mensaje);
}

//Actualización general
void mqttActualizar() {

    mqttConectar();

    if (mqttClient.connected()) {
        mqttClient.loop();
        mqttPublicar();
    }
}

#endif
