#include "leds.h"
#include "memory.h"
#include "ir.h"
#include "sensors.h"
#include "wifi.h"

void setup() {
    ledsInit();
    
    Serial.begin(115200);

    memoryInit();
    irInit();
    
    sensorInit();

    wifiInit();
}
void loop() {
    //modoCambioGradual(50, 1);

    //modoRespiracion(0, 0, 255, 50, 1);

    //modoStrobe(255, 255, 255, 200);
    
    //modoArcoiris(20);

    //modoAleatorio(1000, 255);

    irLeer();
    irActualizar();  
        
    sensorActualizar();

    wifiActualizar();
}
