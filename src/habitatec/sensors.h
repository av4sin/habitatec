#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <DHT.h>

static DHT dht(DHT_DATA_PIN, DHT_SENSOR_TYPE);

static unsigned long ultimaLectura = 0;

static float temperatura = 0;
static float humedad = 0;

void sensorInit() {
    dht.begin();
    Serial.println("Sensor DHT11 iniciado");
}

void sensorActualizar() {
    if (millis() - ultimaLectura < SENSOR_INTERVAL) return;

    ultimaLectura = millis();

    float nuevaHumedad = dht.readHumidity();
    float nuevaTemperatura = dht.readTemperature();

    if (isnan(nuevaHumedad) || isnan(nuevaTemperatura)) {
        Serial.println("Error leyendo el DHT11");
        return;
    }

    humedad = nuevaHumedad;
    temperatura = nuevaTemperatura;

    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.print(" °C | Humedad: ");
    Serial.print(humedad);
    Serial.println(" %");
}

float sensorGetTemperatura() {
    return temperatura;
}

float sensorGetHumedad() {
    return humedad;
}

#endif
