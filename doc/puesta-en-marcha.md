---
layout: manual
title: Puesta en marcha
section: Primeros pasos
description: Carga el sketch, configura Wi-Fi y abre la interfaz web de Habitatec.
permalink: /puesta-en-marcha.html
toc:
  - id: preparar
    label: Preparar Arduino IDE
    icon: fa-screwdriver-wrench
  - id: comprobacion
    label: Primera comprobación
    icon: fa-terminal
previous:
  url: /montaje.html
  title: Montaje eléctrico
next:
  url: /firmware.html
  title: Firmware
---

## Preparar Arduino IDE
{: #preparar }

1. Instala Arduino IDE 2 y el soporte **ESP32 by Espressif Systems**.
2. En el Gestor de bibliotecas instala:
   - `DHT sensor library` y `Adafruit Unified Sensor`.
   - `IRremote` por Armin Joachimsmeyer.
   - `PubSubClient`.
   - `ArduinoJson`.
3. Copia `src/habitatec/secrets.example.h` a `src/habitatec/secrets.h`.
4. Sustituye los valores de Wi-Fi y, si lo necesitas, de MQTT.
5. Abre `src/habitatec/habitatec.ino`.
6. Selecciona la placa ESP32 y el puerto serie correctos.
7. Compila y carga el firmware.

`secrets.h` está excluido de Git. No lo incluyas en capturas ni publicaciones si contiene credenciales reales.

## Primera comprobación
{: #comprobacion }

Abre el monitor serie a `115200 baudios`. Al iniciar se configuran el receptor IR, la memoria, los sensores y el servidor web.

Si la conexión Wi-Fi termina correctamente, abre la dirección IP que muestra el monitor serie. Si transcurren 30 segundos sin conexión, el ESP32 crea el punto de acceso `HabitaTec`; su contraseña es `habitatec123` y su dirección habitual es `http://192.168.4.1`.
