#ifndef IR_H
#define IR_H

#include <Arduino.h>
#include <IRremote.hpp>

#define IR_PIN D3

inline void irInit() {
    IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
    Serial.println("Receptor IR iniciado");
}

inline void irLeer() {

    if (IrReceiver.decode()) {

        uint32_t codigo = IrReceiver.decodedIRData.decodedRawData;

        switch (codigo) {

            // BRILLO Y ENCENDIDO
            case 0xFA05FF00:
                Serial.println("BRILLO +");
                break;

            case 0xFB04FF00:
                Serial.println("BRILLO -");
                break;

            case 0xF906FF00:
                Serial.println("OFF");
                break;

            case 0xF807FF00:
                Serial.println("ON");
                break;


            // COLORES PRINCIPALES
            case 0xF609FF00:
                Serial.println("ROJO");
                break;

            case 0xF708FF00:
                Serial.println("VERDE");
                break;

            case 0xF50AFF00:
                Serial.println("AZUL");
                break;

            case 0xF40BFF00:
                Serial.println("BLANCO");
                break;


            // MATRIZ DE COLORES
            case 0xF20DFF00:
                Serial.println("COLOR 9");
                break;

            case 0xF30CFF00:
                Serial.println("COLOR 10");
                break;

            case 0xF10EFF00:
                Serial.println("COLOR 11");
                break;

            case 0xEA15FF00:
                Serial.println("COLOR 13");
                break;

            case 0xEB14FF00:
                Serial.println("COLOR 14");
                break;

            case 0xE916FF00:
                Serial.println("COLOR 15");
                break;

            case 0xE619FF00:
                Serial.println("COLOR 17");
                break;

            case 0xE718FF00:
                Serial.println("COLOR 18");
                break;

            case 0xE51AFF00:
                Serial.println("COLOR 19");
                break;

            case 0xEE11FF00:
                Serial.println("COLOR 21");
                break;

            case 0xEF10FF00:
                Serial.println("COLOR 22");
                break;

            case 0xED12FF00:
                Serial.println("COLOR 23");
                break;


            // EFECTOS
            case 0xF00FFF00:
                Serial.println("FLASH");
                break;

            case 0xE817FF00:
                Serial.println("STROBE");
                break;

            case 0xE41BFF00:
                Serial.println("FADE");
                break;

            case 0xEC13FF00:
                Serial.println("SMOOTH");
                break;


            // CODIGO NO IDENTIFICADO
            default:
                if (codigo != 0) {
                    Serial.print("CODIGO DESCONOCIDO: 0x");
                    Serial.println(codigo, HEX);
                }
                break;
        }

        IrReceiver.resume();
    }
}

#endif
