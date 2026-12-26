#ifndef MQTT_H
#define MQTT_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "sensors.h"
#include "luminosity.h"
#include "ha_control.h"


//Cliente MQTT
static WiFiClient mqttWifi;
static PubSubClient mqttClient(mqttWifi);

static unsigned long mqttUltimaPublicacion = 0;
static unsigned long mqttUltimoIntento = 0;

static bool mqttDiscoveryPublicado = false;
static unsigned long mqttUltimoEstado = 0;

//Inicializar MQTT
void mqttDiscoverySensor(
    const char* nombre,
    const char* id,
    const char* campo,
    const char* unidad,
    const char* deviceClass,
    const char* stateClass
) {

    StaticJsonDocument<768> json;

    json["name"] = nombre;
    json["unique_id"] = id;
    json["state_topic"] = MQTT_SENSOR_TOPIC;
    json["value_template"] =
        String("{{ value_json.") + campo + " }}";

    json["unit_of_measurement"] = unidad;
    if (strlen(deviceClass) > 0) {
        json["device_class"] = deviceClass;
    }
    json["state_class"] = stateClass;

    json["availability_topic"] = MQTT_AVAILABILITY;
    json["payload_available"] = "online";
    json["payload_not_available"] = "offline";

    JsonObject device = json.createNestedObject("device");
    device["identifiers"][0] = MQTT_DEVICE_ID;
    device["name"] = MQTT_DEVICE_NAME;
    device["manufacturer"] = "HabitaTec";
    device["model"] = "ESP32";

    char topic[128];
    snprintf(
        topic,
        sizeof(topic),
        "homeassistant/sensor/%s/%s/config",
        MQTT_DEVICE_ID,
        id
    );

    char mensaje[768];
    serializeJson(json, mensaje);

    if (!mqttClient.publish(topic, mensaje, true)) {
        Serial.print("Error publicando Discovery: ");
        Serial.println(topic);
    }
}

void mqttDiscovery() {

    mqttDiscoverySensor(
        "Temperatura",
        "habitatec_temperature",
        "temperature",
        "°C",
        "temperature",
        "measurement"
    );

    mqttDiscoverySensor(
        "Humedad",
        "habitatec_humidity",
        "humidity",
        "%",
        "humidity",
        "measurement"
    );

    mqttDiscoverySensor(
        "Luminosidad",
        "habitatec_luminosity",
        "luminosity",
        "%",
        "",
        "measurement"
    );

    haDiscovery(mqttClient);
    mqttDiscoveryPublicado = true;

    Serial.println("MQTT Discovery publicado");
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    haProcesarComando(topic, payload, length);
}

void mqttInit() {
    mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
    mqttClient.setBufferSize(1024);
    mqttClient.setCallback(mqttCallback);
}


//Mantener conexión MQTT
void mqttConectar() {

    if (WiFi.status() != WL_CONNECTED) return;
    if (mqttClient.connected()) return;

    if (millis() - mqttUltimoIntento < MQTT_RECONNECT_INTERVAL) return;
    mqttUltimoIntento = millis();

    Serial.print("Conectando a MQTT... ");

    if (mqttClient.connect(MQTT_DEVICE_ID, MQTT_USER, MQTT_PASSWORD, MQTT_AVAILABILITY, 0, true, "offline")) {

        Serial.println("conectado");

        mqttClient.publish(MQTT_AVAILABILITY, "online", true);
        mqttClient.subscribe(MQTT_CONTROL_TOPIC);

        mqttDiscoveryPublicado = false;

    } else {

        Serial.print("Error MQTT: ");
        Serial.println(mqttClient.state());
    }
}

//Publicar mediciones
void mqttPublicar() {

    if (!mqttClient.connected()) return;

    if (millis() - mqttUltimaPublicacion < MQTT_PUBLISH_INTERVAL) return;
    mqttUltimaPublicacion = millis();

    StaticJsonDocument<192> json;

    json["temperature"] = sensorGetTemperatura();
    json["humidity"] = sensorGetHumedad();
    json["luminosity"] = luminosidadGetPorcentaje();

    char mensaje[192];
    serializeJson(json, mensaje);

    if (mqttClient.publish(MQTT_SENSOR_TOPIC, mensaje)) {
        Serial.print("MQTT: ");
        Serial.println(mensaje);
    }
}

void mqttPublicarEstado() {

    if (!mqttClient.connected()) return;

    if (millis() - mqttUltimoEstado < 1000) return;

    mqttUltimoEstado = millis();

    haPublicarEstado(mqttClient);
}

//Actualización general
void mqttActualizar() {

    mqttConectar();

    if (!mqttClient.connected()) return;

    mqttClient.loop();

    if (!mqttDiscoveryPublicado) {
        mqttDiscovery();
    }

    mqttPublicar();
    mqttPublicarEstado();
}

#endif
