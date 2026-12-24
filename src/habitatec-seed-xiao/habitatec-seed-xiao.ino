#include "leds.h"

void setup() {
    ledsInit();
}

void loop() {
    //modoCambioGradual(50, 1);

    modoRespiracion(0, 0, 255, 50, 1);
}
