#ifndef IR_H
#define IR_H

#include <Arduino.h>
#include <IRremote.hpp>

#define IR_PIN D3

void irInit() {
    IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
}

void irLeer() {
    if (IrReceiver.decode()) {
        Serial.print("Codigo recibido: 0x");
        Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

        IrReceiver.resume();
    }
}

#endif
