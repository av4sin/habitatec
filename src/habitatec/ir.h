#ifndef IR_H
#define IR_H

#include <Arduino.h>
#include <IRremote.hpp>
#include "leds.h"
#include "memory.h"
#include "luminosity.h"

enum ModoIR {
    MODO_FIJO,
    MODO_CAMBIO,
    MODO_ARCOIRIS,
    MODO_STROBE,
    MODO_FLASH,
    MODO_AUTO_LUZ
};

static ModoIR modoActual = MODO_FIJO;
static bool ledsEncendidos = true;

static bool strobeEncendido = false;
static unsigned long tiempoEfecto = 0;

static uint32_t ultimoCodigo = 0;
static unsigned long ultimaRepeticion = 0;

//Guardar el estado actual
void irGuardar() {
    Configuracion config;

    config.modo = modoActual;
    config.rojo = ledsGetR();
    config.verde = ledsGetG();
    config.azul = ledsGetB();
    config.brillo = ledsGetBrillo();
    config.encendido = ledsEncendidos ? 1 : 0;

    memorySave(config);
}

//Recuperar el estado guardado
void irCargar() {
    Configuracion config;

    memoryLoad(config);

    if (config.modo > MODO_AUTO_LUZ) {
        config.modo = MODO_FIJO;
    }

    modoActual = (ModoIR)config.modo;

    ledBrillo = config.brillo;
    setColor(config.rojo, config.verde, config.azul);

    ledsEncendidos = config.encendido;

    if (ledsEncendidos) {
        ledsAplicar();
    } else {
        ledsOff();
    }
}

//Inicializar receptor y memoria
void irInit() {
    irCargar();

    IrReceiver.begin(IR_RECEIVER_PIN, ENABLE_LED_FEEDBACK);

    Serial.println("Receptor IR iniciado");
}

//Seleccionar color
void irColor(uint8_t r, uint8_t g, uint8_t b) {
    if (modoActual != MODO_AUTO_LUZ) {
        modoActual = MODO_FIJO;
    }

    ledsEncendidos = true;

    setColor(r, g, b);
    irGuardar();
}

//Seleccionar efecto
void irModo(ModoIR modo) {
    modoActual = modo;
    ledsEncendidos = true;

    strobeEncendido = false;
    tiempoEfecto = 0;

    irGuardar();
}

//Procesar comandos
void irProcesar(uint32_t codigo) {

    switch (codigo) {

        case 0xFA05FF00:
            ledsSubirBrillo();
            irGuardar();
            Serial.println("BRILLO +");
            break;

        case 0xFB04FF00:
            ledsBajarBrillo();
            irGuardar();
            Serial.println("BRILLO -");
            break;

        case 0xDF20FE00: //boton "Inspire"
            irModo(MODO_AUTO_LUZ);
            Serial.println("AUTO LUMINOSIDAD");
            break;

        case 0xF906FF00:
            ledsEncendidos = false;
            ledsOff();
            if (modoActual == MODO_AUTO_LUZ) {
                irModo(MODO_FIJO);
            }
            irGuardar();
            
            Serial.println("OFF");
            break;

        case 0xF807FF00:
            ledsEncendidos = true;

            ledsAplicar();
            irGuardar();
        
            Serial.println("ON");
            break;

        //Colores
        case 0xF609FF00: irColor(255, 0, 0); break;
        case 0xF708FF00: irColor(0, 255, 0); break;
        case 0xF50AFF00: irColor(0, 0, 255); break;
        case 0xF40BFF00: irColor(255, 255, 255); break;

        //Matriz RGB

        // Columna izquierda
        case 0xF20DFF00: irColor(255, 80, 0); break;    // Naranja
        case 0xEA15FF00: irColor(255, 180, 0); break;   // Naranja amarillento
        case 0xE619FF00: irColor(255, 255, 0); break;   // Amarillo
        case 0xED12FF00: irColor(255, 80, 80); break;   // Salmón / naranja claro
        // Columna central
        case 0xF30CFF00: irColor(0, 255, 100); break;   // Verde pistacho
        case 0xEB14FF00: irColor(0, 255, 255); break;   // Cian / turquesa
        case 0xE718FF00: irColor(0, 100, 255); break;   // Azul celeste
        case 0xEF10FF00: irColor(180, 180, 255); break; // Azul lavanda
        
        // Columna derecha
        case 0xF10EFF00: irColor(80, 0, 255); break;    // Azul violeta
        case 0xE916FF00: irColor(150, 0, 255); break;   // Morado
        case 0xE51AFF00: irColor(255, 0, 150); break;   // Rosa
        case 0xEE11FF00: irColor(255, 150, 80); break;  // Rosa claro
        

        //Efectos
        case 0xF00FFF00:
            irModo(MODO_FLASH);
            Serial.println("FLASH");
            break;

        case 0xE817FF00:
            irModo(MODO_STROBE);
            Serial.println("STROBE");
            break;

        case 0xE41BFF00:
            irModo(MODO_CAMBIO);
            Serial.println("FADE");
            break;

        case 0xEC13FF00:
            irModo(MODO_ARCOIRIS);
            Serial.println("SMOOTH");
            break;

        default:
            if (codigo != 0) {
                Serial.print("CODIGO DESCONOCIDO: 0x");
                Serial.println(codigo, HEX);
            }
            break;
    }
}

//Leer mando
void irLeer() {

    if (!IrReceiver.decode()) return;

    uint32_t codigo = IrReceiver.decodedIRData.decodedRawData;

    bool repeticion =
        IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;

    if (codigo != 0) {
        codigo &= 0xFFFFFF00UL;
    }

    if (repeticion || codigo == 0) {

        codigo = ultimoCodigo;

        if (codigo != 0xFA05FF00 && codigo != 0xFB04FF00) {
            IrReceiver.resume();
            return;
        }

        if (millis() - ultimaRepeticion < IR_REPEAT_INTERVAL) {
            IrReceiver.resume();
            return;
        }

        ultimaRepeticion = millis();

    } else {
        ultimoCodigo = codigo;
        ultimaRepeticion = millis();
    }

    irProcesar(codigo);

    IrReceiver.resume();
}

//Actualizar efectos
void irActualizar() {

    if (!ledsEncendidos) return;

    switch (modoActual) {

        case MODO_FIJO:
            break;

        case MODO_CAMBIO:
            modoCambioGradual(FADE_SPEED, FADE_INCREMENT);
            break;

        case MODO_ARCOIRIS:
            modoArcoiris(RAINBOW_SPEED);
            break;

        case MODO_STROBE:
            modoStrobe(STROBE_SPEED);
            break;

        case MODO_FLASH:
            modoRespiracion(FLASH_SPEED, FLASH_INCREMENT);
            break;

        case MODO_AUTO_LUZ:
            modoBrilloAutomatico(luminosidadGetPorcentaje());
            break;
    }
}

#endif
