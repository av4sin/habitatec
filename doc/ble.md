---
layout: manual
title: Conectividad
section: Funcionamiento
description: La versión 3.0 usa Wi-Fi y un servidor web en lugar de Bluetooth Low Energy.
permalink: /ble.html
toc:
  - id: red
    label: Conexión a la red
    icon: fa-wifi
  - id: ap
    label: Punto de acceso
    icon: fa-broadcast-tower
  - id: pagina
    label: Página web
    icon: fa-link
previous:
  url: /firmware.html
  title: Firmware
next:
  url: /mqtt.html
  title: MQTT y Home Assistant
---

## Conexión a la red
{: #red }

Configura `WIFI_SSID` y `WIFI_PASSWORD` antes de cargar el sketch. Al iniciarse, el ESP32 intenta conectarse durante 30 segundos y muestra su dirección IP por el puerto serie.

## Punto de acceso
{: #ap }

Si no consigue conexión, crea automáticamente una red Wi-Fi propia:

- SSID: `HabitaTec`
- Contraseña: `habitatec123`
- Dirección: `192.168.4.1`

## Página web
{: #pagina }

Abre la IP local o `http://192.168.4.1` desde un teléfono u ordenador conectado a la misma red. La página ofrece lecturas ambientales y el estado visual del cubo.
