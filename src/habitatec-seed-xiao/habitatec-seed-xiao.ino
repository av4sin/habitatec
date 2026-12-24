#include "leds.h"

void setup() {
    ledsInit();
}

void loop() {
    setColor(255, 0, 0);
    delay(1000);

    setColor(0, 255, 0);
    delay(1000);

    setColor(0, 0, 255);
    delay(1000);

    ledsOff();
    delay(1000);

    modoCambioGradual(10, 5);
}
