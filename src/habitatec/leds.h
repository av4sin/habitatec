#ifndef LEDS_H
#define LEDS_H

#include <Arduino.h>
#include "white.h"

static uint8_t ledBrillo = 255;
static uint8_t colorR = 255;
static uint8_t colorG = 255;
static uint8_t colorB = 255;

//Declaración de funciones
void ledsAplicar();
void ledsInit();
void setColor(uint8_t r, uint8_t g, uint8_t b);
void ledsRecuperarColor();
void ledsOff();

void ledsSubirBrillo();
void ledsBajarBrillo();
void ledsSetBrillo(uint8_t brillo);

uint8_t ledsGetBrillo();
uint8_t ledsGetR();
uint8_t ledsGetG();
uint8_t ledsGetB();

void modoCambioGradual(int velocidad, int incremento);

void modoRespiracion(int velocidad, int incremento);
void modoRespiracionUnico(uint8_t r, uint8_t g, uint8_t b, int velocidad, int incremento);

void modoStrobe(int velocidad);
void modoStrobeUnico(uint8_t r, uint8_t g, uint8_t b, int velocidad);

void modoFlash(int velocidad, int incremento);

void modoArcoiris(int velocidad);
void modoAleatorio(int velocidad, uint8_t brillo);
void modoBrilloAutomatico(int luminosidad);

// Comprueba si el color seleccionado es blanco puro
bool ledsEsBlanco(uint8_t r, uint8_t g, uint8_t b) {
    return r == 255 && g == 255 && b == 255;
}

//Aplica color a la salida correspondiente
void ledsAplicar() {

    if (ledsEsBlanco(colorR, colorG, colorB)) {

        // Apagar RGB
        ledcWrite(LED_R_PIN, 0);
        ledcWrite(LED_G_PIN, 0);
        ledcWrite(LED_B_PIN, 0);

        // Activar tira blanca
        ledBlancoSetBrillo(ledBrillo);

    } else {

        // Apagar tira blanca
        ledBlancoOff();

        // Aplicar color RGB
        ledcWrite(LED_R_PIN, (uint16_t)colorR * ledBrillo / 255);
        ledcWrite(LED_G_PIN, (uint16_t)colorG * ledBrillo / 255);
        ledcWrite(LED_B_PIN, (uint16_t)colorB * ledBrillo / 255);
    }

}

void ledsInit() {
    ledcAttach(LED_R_PIN, 5000, 8);
    ledcAttach(LED_G_PIN, 5000, 8);
    ledcAttach(LED_B_PIN, 5000, 8);

    ledBlancoInit();

    ledsOff();
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
    colorR = r;
    colorG = g;
    colorB = b;

    ledsAplicar();
}

void ledsRecuperarColor() {
    ledsAplicar();
}


// Apagar ambas iluminaciones sin borrar el color
void ledsOff() {
    ledcWrite(LED_R_PIN, 0);
    ledcWrite(LED_G_PIN, 0);
    ledcWrite(LED_B_PIN, 0);

    ledBlancoOff();
}

// Modificar brillo
void ledsSubirBrillo() {
    if (ledBrillo <= 230) {
        ledBrillo += 25;
    } else {
        ledBrillo = 255;
    }

    ledsAplicar();
}

void ledsBajarBrillo() {
    if (ledBrillo >= 25) {
        ledBrillo -= 25;
    } else {
        ledBrillo = 0;
    }

    ledsAplicar();
}

void ledsSetBrillo(uint8_t brillo) {
    ledBrillo = brillo;
    ledsAplicar();
}

//Obtener configuración
uint8_t ledsGetBrillo() { return ledBrillo; }
uint8_t ledsGetR() { return colorR; }
uint8_t ledsGetG() { return colorG; }
uint8_t ledsGetB() { return colorB; }

//Efecto FADE
void modoCambioGradual(int velocidad, int incremento) {
    static unsigned long anterior = 0;
    static int brillo = 0;
    static uint8_t fase = 0;

    if (millis() - anterior < velocidad) return;
    anterior = millis();

    brillo += incremento;

    if (brillo >= 255) {
        brillo = 0;
        fase = (fase + 1) % 3;
    }

    switch (fase) {
        case 0: setColor(255 - brillo, brillo, 0); break;
        case 1: setColor(0, 255 - brillo, brillo); break;
        case 2: setColor(brillo, 0, 255 - brillo); break;
    }
}


//Efecto STROBE con el último color seleccionado
void modoStrobe(int velocidad) {
    static unsigned long anterior = 0;
    static bool encendido = false;

    if (millis() - anterior < velocidad) return;
    anterior = millis();

    encendido = !encendido;

    if (encendido) {
        ledsRecuperarColor();
    } else {
        ledsOff();
    }
}

//Efecto respiracion con el último color seleccionado
void modoRespiracion(int velocidad, int incremento) {
    modoRespiracionUnico(
        colorR, colorG, colorB,
        velocidad, incremento
    );
}


//Efecto respiración
void modoRespiracionUnico(uint8_t r, uint8_t g, uint8_t b, int velocidad, int incremento) {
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

    //Aplicar la respiración sin modificar el color original
    uint8_t brilloAplicado =(uint32_t)brillo * ledBrillo / 255;

    if (ledsEsBlanco(r, g, b)) {

        // Respiración de la tira blanca
        ledcWrite(LED_R_PIN, 0);
        ledcWrite(LED_G_PIN, 0);
        ledcWrite(LED_B_PIN, 0);

        ledBlancoSetBrillo(brilloAplicado);

    } else {

        // Respiración RGB
        ledBlancoOff();

        ledcWrite(LED_R_PIN, (uint32_t)r * brillo * ledBrillo / 65025);
        ledcWrite(LED_G_PIN, (uint32_t)g * brillo * ledBrillo / 65025);
        ledcWrite(LED_B_PIN, (uint32_t)b * brillo * ledBrillo / 65025);
    }
}

//Efecto STROBE
void modoStrobeUnico(uint8_t r, uint8_t g, uint8_t b, int velocidad) {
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

//Efecto arcoíris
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

//Efecto aleatorio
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

//Control automático de luminosidad
void modoBrilloAutomatico(int luminosidad) {
    static unsigned long ultimaActualizacion = 0;
    static uint8_t brilloActual = 255;

    if (millis() - ultimaActualizacion < 20) return;
    ultimaActualizacion = millis();

    //Calcular brillo objetivo según la luz ambiental
    uint8_t brilloObjetivo = map(luminosidad, 0, 100, 25, 255);

    //Ajustar suavemente el brillo
    if (brilloActual < brilloObjetivo) {
        brilloActual++;
    }
    else if (brilloActual > brilloObjetivo) {
        brilloActual--;
    }

    ledsSetBrillo(brilloActual);
}

#endif
