
#ifndef WHITE_H
#define WHITE_H

#include <Arduino.h>
#include "config.h"

// Estado de la tira blanca
static uint8_t ledBlancoBrillo = 0;
static bool ledBlancoActivo = false;

// Inicialización
void ledBlancoInit() {
    ledcAttach(
        LED_BLANCO_PIN,
        LED_BLANCO_PWM_FREQ,
        LED_BLANCO_PWM_RES
    );

    ledcWrite(LED_BLANCO_PIN, 0);

    Serial.println("LED blanco inicializado");
}

// Aplicar brillo
void ledBlancoSetBrillo(uint8_t brillo) {
    ledBlancoBrillo = brillo;
    ledBlancoActivo = brillo > 0;

    ledcWrite(LED_BLANCO_PIN, brillo);
}

// Encender
void ledBlancoOn() {
    ledBlancoActivo = true;
    ledcWrite(LED_BLANCO_PIN, ledBlancoBrillo);
}

// Apagar sin borrar el brillo guardado
void ledBlancoOff() {
    ledBlancoActivo = false;
    ledcWrite(LED_BLANCO_PIN, 0);
}

// Consultar estado
uint8_t ledBlancoGetBrillo() {
    return ledBlancoBrillo;
}

bool ledBlancoGetEstado() {
    return ledBlancoActivo;
}

#endif
