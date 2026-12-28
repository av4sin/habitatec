#ifndef MEMORY_H
#define MEMORY_H

#include <Arduino.h>
#include <Preferences.h>

//Configuración a conservar
struct Configuracion {
    uint8_t modo;
    uint8_t rojo;
    uint8_t verde;
    uint8_t azul;
    uint8_t brillo;
    uint8_t encendido;
};

static Preferences memoria;

//Inicializar memoria
void memoryInit() {
    memoria.begin("cubo-led", false);
}

//Guardar configuración
void memorySave(const Configuracion &config) {
    memoria.putUChar("modo", config.modo);
    memoria.putUChar("rojo", config.rojo);
    memoria.putUChar("verde", config.verde);
    memoria.putUChar("azul", config.azul);
    memoria.putUChar("brillo", config.brillo);
    memoria.putUChar("encendido", config.encendido);
}

//Recuperar configuración
void memoryLoad(Configuracion &config) {
    config.modo = memoria.getUChar("modo", 0);
    config.rojo = memoria.getUChar("rojo", 255);
    config.verde = memoria.getUChar("verde", 255);
    config.azul = memoria.getUChar("azul", 255);
    config.brillo = memoria.getUChar("brillo", 255);
    config.encendido = memoria.getUChar("encendido", 1);
}

#endif
