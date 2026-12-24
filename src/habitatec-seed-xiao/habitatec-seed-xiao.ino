#include "leds.h"

void setup() {
    ledsInit();
}

void loop() {
    //modoCambioGradual(50, 1);

    //modoRespiracion(0, 0, 255, 50, 1);

    //modoStrobe(255, 255, 255, 200);
    
    //modoArcoiris(20);

    modoAleatorio(1000, 255);
    
}
