# <img src="img/logo-bien.svg" alt="Logo de Habitatec" width="35"> HABITATEC 

> **Conexión obligatoria del DHT11:** coloca una resistencia de **10 kOhm** entre `VCC` y `DATA` (pull-up). Conecta `VCC` a 3.3 V, `GND` a GND y `DATA` al GPIO 4 (`DHT_PIN`). No conectes el sensor sin esta resistencia si tu módulo no la incorpora.

**Autor:** Gonzalo Mondragón Báscones (av4sin)
**Versión:** `3.0`

Consulta la [wiki 3.0](https://av4sin.github.io/habitatec/) o la [wiki archivada 2.3.2](https://av4sin.github.io/habitatec/v2.3.2.html).

## Resumen

Habitatec 3.0 es un cubo ambiental y de iluminación controlado con un ESP32. Combina sensores de temperatura, humedad y luminosidad con LEDs RGB controlables por mando IR, efectos de iluminación y una interfaz web accesible por Wi-Fi.

## Material necesario

- Placa ESP32 compatible con Arduino IDE, como Seeed Studio XIAO ESP32.
- Sensor DHT11.
- Sensor LDR conectado por el pin analógico.
- Tira o diodos RGB con canales conectados a D0, D1 y D2.
- Receptor IR conectado a D3.
- Resistencia de 10 kOhm para el pull-up de datos.
- Cables Dupont y protoboard.

## Cableado rápido

| Elemento | Pin de ESP32 |
| --- | --- |
| DHT11 VCC | `3V3` |
| DHT11 GND | `GND` |
| DHT11 DATA | GPIO `4` (`D4`) |
| Resistencia 10 kOhm | Entre `VCC` y `DATA` |
| Receptor IR | GPIO `3` (`D3`) |
| LDR | GPIO `5` (`D5`) |
| LED rojo | GPIO `0` (`D0`) |
| LED verde | GPIO `1` (`D1`) |
| LED azul | GPIO `2` (`D2`) |

## Puesta en marcha

1. Instala Arduino IDE y el soporte de placas ESP32.
2. Instala las bibliotecas `DHT`, `IRremote` y las dependencias del núcleo ESP32.
3. Configura `WIFI_SSID` y `WIFI_PASSWORD` en `src/habitatec/habitatec.ino`.
4. Abre el sketch, selecciona la placa y el puerto serie correctos y carga el programa.
5. Abre el monitor serie a `115200 baudios`.
6. Conéctate a la red configurada. Si falla la conexión en 30 segundos, Habitatec crea el punto de acceso `HabitaTec`.

## Interfaz web

En una conexión Wi-Fi normal utiliza la dirección IP mostrada por el monitor serie. En modo punto de acceso conéctate a `HabitaTec` (`habitatec123`) y abre `http://192.168.4.1`.

La página muestra:

- Temperatura y humedad del DHT11.
- Porcentaje de luminosidad del LDR.
- Estado encendido/apagado.
- Modo de iluminación activo.
- Color RGB actual.

Los datos se actualizan desde `/data` cada 2 segundos.

## Control IR

El mando permite seleccionar colores fijos, apagar o encender los LEDs, cambiar el brillo y activar los modos FADE, STROBE, FLASH, arcoíris y brillo automático según la luminosidad ambiental.

La configuración del modo, color y brillo se conserva en la memoria del ESP32.

## MQTT y Home Assistant

HabitaTec publica por MQTT las lecturas de temperatura, humedad y luminosidad, y Home Assistant puede descubrirlas automáticamente mediante MQTT Discovery. Necesitas un broker MQTT accesible desde la red Wi-Fi del ESP32 y las bibliotecas `PubSubClient` y `ArduinoJson`.

Configura el host, el puerto y las credenciales del broker en `src/habitatec/mqtt.h`, carga el firmware y conecta la integración MQTT de Home Assistant al mismo broker. Consulta la [guía de MQTT y Home Assistant](https://av4sin.github.io/habitatec/mqtt.html) para ver los pasos detallados.

## Licencia

Consulta [LICENSE](LICENSE).