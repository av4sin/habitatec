---
layout: manual
title: MQTT y Home Assistant
section: Funcionamiento
description: Configura el broker MQTT y vincula automáticamente las lecturas de HabitaTec con Home Assistant.
permalink: /mqtt.html
toc:
  - id: requisitos
    label: Requisitos
    icon: fa-list-check
  - id: configurar
    label: Configurar HabitaTec
    icon: fa-sliders
  - id: home-assistant
    label: Conectar Home Assistant
    icon: fa-house
  - id: datos
    label: Datos publicados
    icon: fa-chart-line
previous:
  url: /ble.html
  title: Conectividad
next:
  url: /datos.html
  title: Formato de datos
---

HabitaTec puede publicar las lecturas de temperatura, humedad y luminosidad en un broker MQTT. Home Assistant descubre el dispositivo y crea sus entidades automáticamente mediante MQTT Discovery.

## Requisitos
{: #requisitos }

- HabitaTec conectado por Wi-Fi a la misma red local que el broker.
- Un broker MQTT accesible desde esa red, por ejemplo, Mosquitto en Home Assistant o un broker independiente.
- Un usuario y una contraseña configurados en el broker.
- Las bibliotecas `PubSubClient` y `ArduinoJson` instaladas en Arduino IDE, además de las necesarias para el resto del firmware.

El firmware usa MQTT sin TLS en el puerto `1883`. Mantén el broker en una red de confianza y no expongas ese puerto directamente a Internet.

## Configurar HabitaTec
{: #configurar }

Copia `src/habitatec/secrets.example.h` como `src/habitatec/secrets.h` y ajusta estas definiciones:

```cpp
#define MQTT_SERVER "homeassistant"
#define MQTT_PORT 1883
#define MQTT_USER "usuario_mqtt"
#define MQTT_PASSWORD "contraseña_mqtt"
```

`MQTT_SERVER` debe ser el nombre de host o la dirección IP del broker tal como se resuelve desde el ESP32. Si `homeassistant` no se resuelve en tu red o el broker está en otro equipo, sustitúyelo por la dirección correcta. Usa las credenciales creadas en el broker; no tienen por qué ser las de inicio de sesión de Home Assistant.

Guarda los cambios, compila y vuelve a cargar el firmware. HabitaTec intenta conectarse cuando tiene Wi-Fi y reintenta cada 5 segundos si falla.

## Conectar Home Assistant
{: #home-assistant }

1. Configura e inicia un broker MQTT. Si usas el complemento Mosquitto en Home Assistant, crea allí un usuario para HabitaTec.
2. En Home Assistant, abre **Ajustes → Dispositivos y servicios** y añade la integración **MQTT**. Indica el host, el puerto y las credenciales del mismo broker que configuraste en el firmware.
3. Comprueba que MQTT Discovery está habilitado en la integración.
4. Reinicia Habitatec o espera a que se conecte al broker. En Home Assistant, busca el dispositivo **HabitaTec** en la integración MQTT; debe incluir las entidades Temperatura, Humedad, Luminosidad e Iluminación.

Home Assistant y HabitaTec deben poder alcanzar el mismo broker. El nombre `homeassistant` es solo el valor predeterminado del firmware: puede requerir un nombre de host o una IP distintos según tu instalación.

## Datos publicados
{: #datos }

Cada 5 segundos, HabitaTec publica un objeto JSON en `habitatec/sensors`:

```json
{
  "temperature": 25.0,
  "humidity": 50.0,
  "luminosity": 62
}
```

El firmware publica la disponibilidad del dispositivo en `habitatec/status` con los valores `online` y `offline`. También publica la configuración MQTT Discovery bajo el prefijo `homeassistant`; estas entidades se crean automáticamente y no es necesario definirlas manualmente.

| Tópico | Contenido | Uso |
| --- | --- | --- |
| `habitatec/sensors` | JSON con temperatura, humedad y luminosidad | Estado de los sensores; se publica cada 5 segundos. |
| `habitatec/status` | `online` o `offline` | Disponibilidad del dispositivo; el estado se conserva en el broker. |
| `homeassistant/sensor/habitatec/<id>/config` | Configuración JSON | Descubrimiento de cada sensor en Home Assistant; configuración retenida. |
| `habitatec/control` | Comando JSON de la luz | Control recibido desde Home Assistant. |
| `habitatec/light/state` | Estado JSON de la luz | Color, brillo, encendido y efecto; estado retenido. |
| `homeassistant/light/habitatec/iluminacion/config` | Configuración JSON | Descubrimiento de la luz en Home Assistant; configuración retenida. |

Los nombres y tópicos se pueden cambiar en `src/habitatec/config.h`. Las credenciales se mantienen en `src/habitatec/secrets.h`, que no debe compartirse ni versionarse.

## Comandos de iluminación

Envía un objeto JSON a `habitatec/control`. Se admiten estos campos:

```json
{"state":"ON","brightness":180,"color":{"r":255,"g":80,"b":0},"effect":"Arcoiris"}
```

| Campo | Valores | Uso |
| --- | --- | --- |
| `state` | `ON`, `OFF` | Enciende o apaga sin borrar el color guardado. |
| `brightness` | 0 a 255 | Ajusta el brillo global. |
| `color.r`, `color.g`, `color.b` | 0 a 255 | Cambia el color RGB y activa el modo fijo. |
| `effect` | `Fijo`, `FADE`, `Arcoiris`, `STROBE`, `FLASH`, `Brillo automatico` | Selecciona el modo de iluminación. |
