#ifndef LEDS_H
#define LEDS_H

#include <Arduino.h>

#define LED_R D0
#define LED_G D1
#define LED_B D2

//Declaro las funciones
inline void ledsInit();
inline void setColor(uint8_t r, uint8_t g, uint8_t b);
inline void ledsOff();

void ledsInit() {
    ledcAttach(LED_R, 5000, 8);
    ledcAttach(LED_G, 5000, 8);
    ledcAttach(LED_B, 5000, 8);

    ledsOff();
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
    ledcWrite(LED_R, r);
    ledcWrite(LED_G, g);
    ledcWrite(LED_B, b);
}

void ledsOff() {
    setColor(0, 0, 0);
}

void modoCambioGradual(int velocidad, int incremento) {
    static uint8_t fase = 0; //Indica el color que ilumuna ese momento 0R 1G 2B
    static unsigned long anterior = 0; //Instante de la ultima actualizacionde led
    static int brillo = 0;
    static int direccion = 1; //Aumenta el brillo -1 lo decrementa

    if (millis() - anterior < velocidad) return;
    anterior = millis();

    brillo += direccion * incremento;

    if (brillo >= 255) {
        brillo = 255;
        direccion = -1;
    }

    if (brillo <= 0) {
        brillo = 0;
        direccion = 1;
        fase = (fase + 1) % 3;
    }

    switch (fase) {
        case 0: setColor(brillo, 0, 0); break;
        case 1: setColor(0, brillo, 0); break;
        case 2: setColor(0, 0, brillo); break;
    }
}

#endif
