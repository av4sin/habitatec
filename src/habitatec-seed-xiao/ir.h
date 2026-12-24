#ifndef IR_H
#define IR_H

#include <Arduino.h>
#include <IRremote.hpp>
#include "leds.h"

#define IR_PIN D3

enum ModoIR {
    MODO_FIJO,
    MODO_CAMBIO,
    MODO_ARCOIRIS,
    MODO_STROBE,
    MODO_FADE,
    MODO_SMOOTH,
    MODO_APAGADO
};

static ModoIR modoActual = MODO_FIJO;
static bool ledsEncendidos = true;

//Inicializar receptor
void irInit() {
    IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
    Serial.println("Receptor IR iniciado");
}

//Seleccionar color
void irColor(uint8_t r, uint8_t g, uint8_t b) {
    ledsEncendidos = true;
    modoActual = MODO_FIJO;
    setColor(r, g, b);
}

//Leer botones
void irLeer() {

    if (!IrReceiver.decode()) return;

    uint32_t codigo = IrReceiver.decodedIRData.decodedRawData;

    switch (codigo) {

        //Modificar el brillo
        case 0xFA05FF00:
            ledBrillo = min(255, ledBrillo + 25);
            Serial.println("BRILLO +");
            break;

        case 0xFB04FF00:
            ledBrillo = max(0, ledBrillo - 25);
            Serial.println("BRILLO -");
            break;

        //Gestionar encendido/off
        case 0xF906FF00:
            ledsEncendidos = false;
            modoActual = MODO_APAGADO;
            ledsOff();
            Serial.println("OFF");
            break;

        case 0xF807FF00:
            ledsEncendidos = true;
            modoActual = MODO_FIJO;
            setColor(255, 255, 255);
            Serial.println("ON");
            break;

        //Colores
        case 0xF609FF00: irColor(255, 0, 0); Serial.println("ROJO"); break;
        case 0xF708FF00: irColor(0, 255, 0); Serial.println("VERDE"); break;
        case 0xF50AFF00: irColor(0, 0, 255); Serial.println("AZUL"); break;
        case 0xF40BFF00: irColor(255, 255, 255); Serial.println("BLANCO"); break;

        // MATRIZ RGB
        case 0xF20DFF00: irColor(255, 80, 0); Serial.println("COLOR 9"); break;
        case 0xF30CFF00: irColor(255, 180, 0); Serial.println("COLOR 10"); break;
        case 0xF10EFF00: irColor(255, 255, 0); Serial.println("COLOR 11"); break;
        case 0xEA15FF00: irColor(0, 255, 100); Serial.println("COLOR 13"); break;
        case 0xEB14FF00: irColor(0, 255, 255); Serial.println("COLOR 14"); break;
        case 0xE916FF00: irColor(0, 100, 255); Serial.println("COLOR 15"); break;
        case 0xE619FF00: irColor(80, 0, 255); Serial.println("COLOR 17"); break;
        case 0xE718FF00: irColor(150, 0, 255); Serial.println("COLOR 18"); break;
        case 0xE51AFF00: irColor(255, 0, 150); Serial.println("COLOR 19"); break;
        case 0xEE11FF00: irColor(255, 80, 80); Serial.println("COLOR 21"); break;
        case 0xEF10FF00: irColor(180, 180, 255); Serial.println("COLOR 22"); break;
        case 0xED12FF00: irColor(255, 150, 80); Serial.println("COLOR 23"); break;

        // EFECTOS
        case 0xF00FFF00:
            modoActual = MODO_STROBE;
            ledsEncendidos = true;
            Serial.println("FLASH");
            break;

        case 0xE817FF00:
            modoActual = MODO_STROBE;
            ledsEncendidos = true;
            Serial.println("STROBE");
            break;

        case 0xE41BFF00:
            modoActual = MODO_CAMBIO;
            ledsEncendidos = true;
            Serial.println("FADE");
            break;

        case 0xEC13FF00:
            modoActual = MODO_ARCOIRIS;
            ledsEncendidos = true;
            Serial.println("SMOOTH");
            break;

        default:
            if (codigo != 0) {
                Serial.print("CODIGO DESCONOCIDO: 0x");
                Serial.println(codigo, HEX);
            }
            break;
    }

    IrReceiver.resume();
}

//Ejecutar continuamente el efecto seleccionado
void irActualizar() {

    if (!ledsEncendidos) return;

    switch (modoActual) {

        case MODO_CAMBIO:
            modoCambioGradual(10, 1);
            break;

        case MODO_ARCOIRIS:
            modoArcoiris(20);
            break;

        case MODO_STROBE:
            modoStrobe(255, 255, 255, 150);
            break;

        default:
            break;
    }
}

#endif
