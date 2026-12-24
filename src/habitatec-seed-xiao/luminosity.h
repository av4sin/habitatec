#ifndef LUMINOSIDAD_H
#define LUMINOSIDAD_H

#include <Arduino.h>

#define LDR_PIN D5

static int luminosidad = 0;

void luminosidadInit() {
    pinMode(LDR_PIN, INPUT);
    analogReadResolution(12);

    Serial.println("Sensor LDR iniciado");
}

void luminosidadActualizar() {
    static unsigned long ultimaLectura = 0;

    if (millis() - ultimaLectura < 500) return;
    ultimaLectura = millis();

    luminosidad = analogRead(LDR_PIN);

    Serial.print("Luminosidad ADC: ");
    Serial.println(luminosidad);
}

int luminosidadGet() {
    return luminosidad;
}

#endif