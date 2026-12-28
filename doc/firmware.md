---
layout: manual
title: Firmware
section: Funcionamiento
description: El sketch coordina sensores, mando IR, LEDs, memoria Wi-Fi y servidor web.
permalink: /firmware.html
toc:
  - id: lecturas
    label: Lecturas
    icon: fa-chart-line
  - id: modulos
    label: Módulos
    icon: fa-puzzle-piece
  - id: intervalos
    label: Intervalos
    icon: fa-clock
  - id: red
    label: Red y MQTT
    icon: fa-network-wired
previous:
  url: /puesta-en-marcha.html
  title: Puesta en marcha
next:
  url: /ble.html
  title: Conectividad
---

## Lecturas
{: #lecturas }

El DHT11 se lee cada 2 segundos. La última temperatura y humedad válidas se mantienen en memoria y se sirven por el endpoint `/data`. Si una lectura contiene `NaN`, se conserva el último valor válido y se informa del error por el puerto serie.

El LDR se actualiza cada medio segundo. Su lectura analógica de 12 bits se convierte a un porcentaje de 0 a 100.

## Módulos
{: #modulos }

| Módulo | Función |
| --- | --- |
| `leds.h` | Genera señales PWM, efectos y colores RGB. |
| `ir.h` | Descifra el mando, cambia modos y guarda la configuración. |
| `memory.h` | Conserva modo, RGB y brillo con `Preferences`. |
| `sensors.h` | Lee temperatura y humedad. |
| `luminosity.h` | Lee y convierte el valor del LDR. |
| `wifi.h` | Conecta a una red o crea el punto de acceso. |
| `server.h` | Sirve la página web y el JSON en `/data`. |
| `mqtt.h` | Publica lecturas y disponibilidad, y anuncia sensores mediante MQTT Discovery. |
| `ha_control.h` | Descubre y controla la iluminación desde Home Assistant. |

## Intervalos
{: #intervalos }

| Acción | Intervalo |
| --- | --- |
| Lectura DHT11 | 2 segundos |
| Lectura LDR | 0.5 segundos |
| Actualización web | 2 segundos |
| Publicación MQTT | 5 segundos |
| Intento de conexión Wi-Fi | 30 segundos |
| Reintento MQTT | 5 segundos |

## Red y MQTT
{: #red }

El firmware intenta Wi-Fi antes de iniciar el servidor web y MQTT. Si no obtiene una dirección IP, crea el punto de acceso después de 30 segundos.

MQTT solo se conecta si el ESP32 tiene una dirección en modo estación. Al reconectar, vuelve a publicar las configuraciones de Discovery y se suscribe a `habitatec/control`.
