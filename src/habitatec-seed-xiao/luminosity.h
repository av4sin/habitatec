#ifndef LUMINOSIDAD_H
#define LUMINOSIDAD_H

#include <Arduino.h>

#define LDR_PIN D5

static int luminosidad = 0;
static int luminosidadPorcentaje = 0;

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

    //Convertir lectura ADC a porcentaje
    luminosidadPorcentaje = map(luminosidad, 0, 4095, 100, 0);
    luminosidadPorcentaje = constrain(luminosidadPorcentaje, 0, 100);

    Serial.print("Luminosidad: ");
    Serial.print(luminosidadPorcentaje);
    Serial.println(" %");
}

int luminosidadGet() {
    return luminosidad;
}

int luminosidadGetPorcentaje() {
    return luminosidadPorcentaje;
}

#endif
