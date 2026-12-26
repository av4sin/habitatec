#ifndef HA_CONTROL_H
#define HA_CONTROL_H

#include <Arduino.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "ir.h"

//Efectos
const char* haGetEffect() {
    switch (modoActual) {
        case MODO_FIJO:       return "Fijo";
        case MODO_CAMBIO:     return "FADE";
        case MODO_ARCOIRIS:   return "Arcoiris";
        case MODO_STROBE:     return "STROBE";
        case MODO_FLASH:      return "FLASH";
        case MODO_AUTO_LUZ:   return "Brillo automatico";
        default:              return "Fijo";
    }
}

//Dar a conocer el estado actual
void haPublicarEstado(PubSubClient& client) {

    StaticJsonDocument<256> doc;

    doc["state"] = ledsEncendidos ? "ON" : "OFF";
    doc["brightness"] = ledsGetBrillo();

    JsonObject color = doc.createNestedObject("color");
    color["r"] = ledsGetR();
    color["g"] = ledsGetG();
    color["b"] = ledsGetB();

    doc["effect"] = haGetEffect();

    char buffer[256];
    serializeJson(doc, buffer);

    client.publish(MQTT_LIGHT_STATE_TOPIC, buffer, true);
}

//Descubrimiento automatico para HomeAssitant
void haDiscovery(PubSubClient& client) {

    StaticJsonDocument<768> doc;

    doc["name"] = "Iluminacion";
    doc["unique_id"] = "habitatec_iluminacion";
    doc["schema"] = "json";

    doc["command_topic"] = MQTT_CONTROL_TOPIC;
    doc["state_topic"] = MQTT_LIGHT_STATE_TOPIC;

    doc["brightness"] = true;
    doc["supported_color_modes"][0] = "rgb";
    doc["color_mode"] = true;

    JsonArray effects = doc.createNestedArray("effect_list");
    effects.add("Fijo");
    effects.add("FADE");
    effects.add("Arcoiris");
    effects.add("STROBE");
    effects.add("FLASH");
    effects.add("Brillo automatico");

    doc["effect"] = true;

    doc["availability_topic"] = MQTT_AVAILABILITY;
    doc["payload_available"] = "online";
    doc["payload_not_available"] = "offline";

    JsonObject device = doc.createNestedObject("device");
    device["identifiers"][0] = MQTT_DEVICE_ID;
    device["name"] = MQTT_DEVICE_NAME;
    device["manufacturer"] = "HabitaTec";
    device["model"] = "ESP32-S3";

    char buffer[768];
    serializeJson(doc, buffer);

    client.publish(HA_LIGHT_CONFIG_TOPIC, buffer, true);
}

//Procesar comandos desde H.A.
void haProcesarComando(char* topic, byte* payload, unsigned int length) {

    StaticJsonDocument<256> doc;

    DeserializationError error = deserializeJson(doc, payload, length);

    if (error) {
        Serial.println("Error leyendo comando MQTT de Home Assistant");
        return;
    }

    //ENCENDIDO / APAGADO
    if (doc.containsKey("state")) {

        const char* state = doc["state"];

        if (strcmp(state, "OFF") == 0) {
            irProcesar(0xF906FF00);
            ledsEncendidos = false;
            ledsOff();
            irGuardar();
        }

        if (strcmp(state, "ON") == 0) {
            irProcesar(0xF807FF00);
        }
    }

    //COLOR RGB
    if (doc.containsKey("color")) {

        JsonObject color = doc["color"];

        uint8_t r = color["r"] | 255;
        uint8_t g = color["g"] | 255;
        uint8_t b = color["b"] | 255;

        irColor(r, g, b);
    }

    //BRILLO
    if (doc.containsKey("brightness")) {

        uint8_t brillo = doc["brightness"];

        ledsSetBrillo(brillo);
        irGuardar();
    }

    //EFECTOS

    if (doc.containsKey("effect")) {

        const char* effect = doc["effect"];

        if (strcmp(effect, "Fijo") == 0)
            irModo(MODO_FIJO);

        else if (strcmp(effect, "FADE") == 0)
            irModo(MODO_CAMBIO);

        else if (strcmp(effect, "Arcoiris") == 0)
            irModo(MODO_ARCOIRIS);

        else if (strcmp(effect, "STROBE") == 0)
            irModo(MODO_STROBE);

        else if (strcmp(effect, "FLASH") == 0)
            irModo(MODO_FLASH);

        else if (strcmp(effect, "Brillo automatico") == 0)
            irModo(MODO_AUTO_LUZ);
    }

    Serial.println("Comando recibido desde Home Assistant");
}

#endif
