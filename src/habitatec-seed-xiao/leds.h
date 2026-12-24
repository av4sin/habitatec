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

#endif
