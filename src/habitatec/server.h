#ifndef SERVER_H
#define SERVER_H

#include <Arduino.h>
#include <WebServer.h>

#include "leds.h"
#include "ir.h"
#include "sensors.h"
#include "luminosity.h"

static WebServer servidor(80);

// Página web
const char paginaWeb[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>HabitaTec</title>
<style>
#color {
    width: 100px;
    height: 100px;
    border: 1px solid #999;
    margin-top: 10px;
    background: white;
}
</style>
</head>

<body>

<h1>HabitaTec</h1>

<h2>Datos del ambiente</h2>

<p>Temperatura: <span class="valor" id="temperatura">--</span> °C</p>
<p>Humedad: <span class="valor" id="humedad">--</span> %</p>
<p>Luminosidad: <span class="valor" id="luminosidad">--</span> %</p>

<h2>Iluminación</h2>

<p>Modo: <span id="modo">Cargando...</span></p>

<p>Color actual:</p>
<div id="color"></div>

<div id="estado">Conectando...</div>

<script>
async function actualizar() {
    try {
        const respuesta = await fetch('/data');
        if (!respuesta.ok) throw new Error();

        const datos = await respuesta.json();

        document.getElementById('temperatura').textContent = datos.temperatura;
        document.getElementById('humedad').textContent = datos.humedad;
        document.getElementById('luminosidad').textContent = datos.luminosidad;

        document.getElementById('modo').textContent =
            datos.estado + ' - ' + datos.modo;

        document.getElementById('color').style.background =
            `rgb(${datos.rojo}, ${datos.verde}, ${datos.azul})`;

        document.getElementById('estado').textContent = 'Conectado';

    } catch (error) {
        document.getElementById('estado').textContent = 'Sin conexión con el cubo';
    }
}

actualizar();
setInterval(actualizar, 2000);
</script>

</body>
</html>
)rawliteral";

//Obtener nombre del modo actual
String serverGetModo() {
    switch (modoActual) {
        case MODO_FIJO: return "Fijo";
        case MODO_CAMBIO: return "FADE";
        case MODO_ARCOIRIS: return "Arcoiris";
        case MODO_STROBE: return "STROBE";
        case MODO_FLASH: return "FLASH";
        case MODO_AUTO_LUZ: return "BRILLO AUTOMATICO";
        default: return "Desconocido";
    }
}

void serverData() {
    String json = "{";

    json += "\"temperatura\":" + String(sensorGetTemperatura(), 1) + ",";
    json += "\"humedad\":" + String(sensorGetHumedad(), 1) + ",";
    json += "\"luminosidad\":" + String(luminosidadGetPorcentaje()) + ",";

    json += "\"rojo\":" + String(ledsGetR()) + ",";
    json += "\"verde\":" + String(ledsGetG()) + ",";
    json += "\"azul\":" + String(ledsGetB()) + ",";

    json += "\"modo\":\"" + serverGetModo() + "\",";
    json += "\"estado\":\"" + String(ledsEncendidos ? "Encendido" : "Apagado") + "\"";

    json += "}";

    servidor.send(200, "application/json", json);
}

//Inicializar servidor
void serverInit() {

    servidor.on("/", HTTP_GET, []() {
        servidor.send_P(200, "text/html", paginaWeb);
    });

    servidor.on("/data", HTTP_GET, serverData); //Servidor json para recoger los datos

    servidor.begin();

    Serial.println("Servidor web iniciado");
    Serial.println("Puerto: 80");
}

// Atender peticiones
void serverActualizar() {
    servidor.handleClient();
}

#endif
