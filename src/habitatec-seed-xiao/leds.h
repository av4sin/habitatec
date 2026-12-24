#ifndef LEDS_H
#define LEDS_H

#include <Arduino.h>

#define LED_R D0
#define LED_G D1
#define LED_B D2

//Declaro las funciones
void ledsInit();
void setColor(uint8_t r, uint8_t g, uint8_t b);
void ledsOff();
static uint8_t ledBrillo = 255;

void ledsInit() {
    ledcAttach(LED_R, 5000, 8);
    ledcAttach(LED_G, 5000, 8);
    ledcAttach(LED_B, 5000, 8);

    ledsOff();
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
    ledcWrite(LED_R, (uint16_t)r * ledBrillo / 255);
    ledcWrite(LED_G, (uint16_t)g * ledBrillo / 255);
    ledcWrite(LED_B, (uint16_t)b * ledBrillo / 255);
}

void ledsOff() {
    setColor(0, 0, 0);
}

void modoCambioGradual(int velocidad, int incremento) { //Cuanto más alto el numero de velocidad, más lento
    static unsigned long anterior = 0; //Instante de la ultima actualizacionde led
    static int brillo = 0;
    static uint8_t fase = 0; //Indica el color que ilumuna ese momento 0R 1G 2B

    if (millis() - anterior < velocidad) return;
    anterior = millis();

    brillo += incremento;

    if (brillo >= 255) {
        brillo = 0;
        fase = (fase + 1) % 3;
    }

    switch (fase) {
        case 0:
            setColor(255 - brillo, brillo, 0); 
            break;

        case 1:
            setColor(0, 255 - brillo, brillo);
            break;

        case 2:
            setColor(brillo, 0, 255 - brillo);
            break;
    }
}

void modoRespiracion(uint8_t r, uint8_t g, uint8_t b, int velocidad, int incremento) {
    static unsigned long anterior = 0;
    static int brillo = 0;
    static int direccion = 1;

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
    }

    setColor(r * brillo / 255, g * brillo / 255, b * brillo / 255);
}

void modoStrobe(uint8_t r, uint8_t g, uint8_t b, int velocidad) {
    static unsigned long anterior = 0;
    static bool encendido = false;

    if (millis() - anterior < velocidad) return;
    anterior = millis();

    encendido = !encendido;

    if (encendido) {
        setColor(r, g, b);
    } else {
        ledsOff();
    }
}

void modoArcoiris(int velocidad) {
    static unsigned long anterior = 0;
    static uint16_t tono = 0;

    if (millis() - anterior < velocidad) return;
    anterior = millis();

    tono = (tono + 1) % 360;

    int region = tono / 60;
    int resto = (tono % 60) * 255 / 60;

    int r, g, b;

    switch (region) {
        case 0: r = 255; g = resto; b = 0; break;
        case 1: r = 255 - resto; g = 255; b = 0; break;
        case 2: r = 0; g = 255; b = resto; break;
        case 3: r = 0; g = 255 - resto; b = 255; break;
        case 4: r = resto; g = 0; b = 255; break;
        default: r = 255; g = 0; b = 255 - resto; break;
    }

    setColor(r, g, b);
}

void modoAleatorio(int velocidad, uint8_t brillo) {
     static unsigned long anterior = 0;

    if (millis() - anterior < velocidad) return;
    anterior = millis();

    uint8_t r = random(256);
    uint8_t g = random(256);
    uint8_t b = random(256);

    uint8_t maximo = max(r, max(g, b));

    if (maximo > 0) {
        r = (uint16_t)r * brillo / maximo;
        g = (uint16_t)g * brillo / maximo;
        b = (uint16_t)b * brillo / maximo;
    }

    setColor(r, g, b);
}
#endif
