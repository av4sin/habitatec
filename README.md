# <img src="img/logo-bien.svg" alt="Logo de Habitatec" width="35"> HABITATEC

![Versión](https://img.shields.io/badge/versi%C3%B3n-3.1.2-blue)
![Plataforma](https://img.shields.io/badge/plataforma-ESP32-red)
![Framework](https://img.shields.io/badge/framework-Arduino-00979D)
![Licencia](https://img.shields.io/badge/licencia-GNU%20GPL--3.0-green)
![Estado](https://img.shields.io/badge/estado-activo-success)

**Autor:** Gonzalo Mondragón Báscones (av4sin)

Consulta la [wiki](https://av4sin.github.io/habitatec/) y el [archivo de la versión 2.3.2](https://av4sin.github.io/habitatec/v2.3.2.html).

## Descripción

Habitatec es un cubo ambiental y de iluminación basado en ESP32. Mide temperatura, humedad y luminosidad; controla iluminación RGB por mando infrarrojo, MQTT y Home Assistant; sirve una interfaz web local; y conserva el estado de iluminación en memoria no volátil.

## Funcionalidades

- Lectura de temperatura y humedad con DHT11.
- Medición analógica de luminosidad ambiental con LDR.
- LEDs RGB con control PWM de 8 bits por canal.
- Modos fijo, FADE, arcoíris, STROBE, FLASH y brillo automático.
- Control IR con subidas/bajadas de brillo y apagado encendido.
- Persistencia de modo, color, brillo y estado.
- Servidor web HTTP en el puerto 80.
- JSON de sensores y estado en `/data`.
- Publicación MQTT cada 5 segundos.
- Descubrimiento MQTT y entidad de luz para Home Assistant.
- Punto de acceso Wi-Fi de emergencia.

## Componentes necesarios

| Componente | Especificación recomendada | Uso |
| --- | --- | --- |
| ESP32 | Seeed Studio XIAO ESP32 u ESP32 3.3 V compatible | Controlador principal |
| DHT11 | Sensor o módulo con salida digital | Temperatura y humedad |
| LDR | Fotocelda; usa divisor resistivo | Luminosidad |
| Receptor IR | VS1838B, TSOP4838 u equivalente a 3.3 V | Recepción del mando |
| LEDs RGB | Ánodo común o diodos controlados por resistencias | Iluminación |
| Resistencias | 10 kOhm para DHT11; resistencias apropiadas para LEDs/LDR | Pull-up y protección |
| Alimentación | Fuente estable de 3.3 V/5 V según la placa y los LEDs | Alimentación |
| Broker MQTT | Mosquitto, Home Assistant o broker compatible | Integración opcional |

Nunca conectes la salida de 5 V directamente a los GPIO del ESP32. La lógica debe funcionar a 3.3 V.

## Conexiones

| Componente | Conexión ESP32 | Nota |
| --- | --- | --- |
| DHT11 VCC | `3V3` | 3.3 V |
| DHT11 GND | `GND` | Masa común |
| DHT11 DATA | GPIO 4 (`D4`) | Pull-up de 10 kOhm entre 3V3 y DATA |
| Receptor IR VCC | `3V3` | 3.3 V |
| Receptor IR GND | `GND` | Masa común |
| Receptor IR OUT | GPIO 3 (`D3`) | Entrada digital |
| LDR | GPIO 5 (`D5`) / divisor resistivo | Entrada ADC de 12 bits |
| LED RGB rojo | GPIO 0 (`D0`) | PWM |
| LED RGB verde | GPIO 1 (`D1`) | PWM |
| LED RGB azul | GPIO 2 (`D2`) | PWM |
| LED integrado opcional | GPIO 21 | Indicador de Wi-Fi |

Para el DHT11, conecta obligatoriamente la resistencia pull-up si el módulo no la incluye. Haz el montaje con la placa desconectada y comprueba polaridades y masa común antes de alimentar.

## Preparación

1. Instala Arduino IDE 2 y el soporte **ESP32 by Espressif Systems**.
2. Selecciona la placa ESP32 correspondiente a tu modelo.
3. Instala las bibliotecas:
   - `DHT sensor library` y `Adafruit Unified Sensor`.
   - `IRremote` por Armin Joachimsmeyer.
   - `PubSubClient`.
   - `ArduinoJson`.
4. Copia `src/habitatec/secrets.example.h` como `src/habitatec/secrets.h`.
5. Configura Wi-Fi y, si se usa, MQTT en `secrets.h`.
6. Abre `src/habitatec/habitatec.ino`, selecciona el puerto serie y carga el firmware.
7. Abre el monitor serie a `115200 baudios`.

`secrets.h` está excluido de Git para evitar publicar credenciales. No publiques valores reales.

## Uso

### Interfaz web

- Conexión normal: usa la IP mostrada por el monitor serie.
- Punto de acceso: conéctate a `HabitaTec`, contraseña `habitatec123`, y abre `http://192.168.4.1`.
- La red STA tiene una espera máxima de 30 segundos. Si no conecta, se activa el punto de acceso.
- El estado ambiental se obtiene de `/data` cada 2 segundos.

### Mando IR

El firmware reconoce los códigos RAW específicos incluidos en `ir.h`. El mando puede cambiar entre rojo, verde, azul y otros colores; subir o bajar el brillo; encender/apagar; y seleccionar FADE, STROBE, FLASH, arcoíris o brillo automático.

Los códigos son específicos del mando probado. Si tu mando usa códigos diferentes, identifica los valores con el monitor serie y actualiza `irProcesar()`.

### MQTT y Home Assistant

MQTT permite publicar las tres mediciones y controlar la iluminación desde Home Assistant mediante MQTT Discovery.

Tópicos principales:

| Tópico | Contenido |
| --- | --- |
| `habitatec/sensors` | Temperatura, humedad y luminosidad en JSON |
| `habitatec/status` | `online` / `offline` |
| `habitatec/control` | Comandos JSON de la luz |
| `habitatec/light/state` | Estado JSON de encendido, brillo, color y efecto |

La configuración predeterminada usa MQTT sin TLS en el puerto 1883. Mantén el broker en una red de confianza.

## Endpoints y datos

- `GET /` — página web.
- `GET /data` — JSON con temperatura, humedad, luminosidad, color, modo y estado.

Los valores se expresan en grados Celsius, porcentaje relativo y porcentaje de luminosidad.

## Arquitectura

```text
DHT11 ──> sensor.h ──┐
LDR ────> luminosity.h ─┼─> loop() ──> servidor web / MQTT
Mando IR -> ir.h ──────┘          └──> LEDs PWM
Preferences ─> memory.h <────────> ir.h
```

## Intervalos

| Acción | Intervalo |
| --- | --- |
| DHT11 | 2 s |
| LDR | 500 ms |
| Página `/data` | Actualización 2 s |
| MQTT | 5 s |
| Reintento MQTT | 5 s |
| Espera Wi-Fi | 30 s |

## Solución de problemas

Consulta la [wiki de montaje](https://av4sin.github.io/habitatec/montaje.html) y la [guía de problemas](https://av4sin.github.io/habitatec/problemas.html).

- Si no aparece la IP, abre el monitor serie y espera la activación del punto de acceso.
- Si falla el DHT11, revisa DATA=GPIO4, 3.3 V, GND y la resistencia pull-up.
- Si MQTT no conecta, verifica IP/DNS, puerto, usuario, contraseña y red.
- Si el DHT11 o el ADC muestran valores incorrectos, revisa alimentaciones y masas comunes.

## Documentación

- [Wiki completa](https://av4sin.github.io/habitatec/)
- [Montaje eléctrico](https://av4sin.github.io/habitatec/montaje.html)
- [Puesta en marcha](https://av4sin.github.io/habitatec/puesta-en-marcha.html)
- [Firmware](https://av4sin.github.io/habitatec/firmware.html)
- [Wi-Fi y red](https://av4sin.github.io/habitatec/ble.html)
- [MQTT y Home Assistant](https://av4sin.github.io/habitatec/mqtt.html)
- [Formato de datos](https://av4sin.github.io/habitatec/datos.html)
- [Solución de problemas](https://av4sin.github.io/habitatec/problemas.html)

## Licencia

Consulta [LICENSE](LICENSE).