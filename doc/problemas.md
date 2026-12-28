---
layout: manual
title: Solución de problemas
section: Ayuda
description: Comprueba Wi-Fi, sensores, IR, LEDs y valores mostrados por la interfaz web.
permalink: /problemas.html
toc:
  - id: wifi
    label: No abre la interfaz web
    icon: fa-wifi
  - id: dht
    label: El DHT11 da error
    icon: fa-triangle-exclamation
  - id: valores
    label: Los valores parecen antiguos
    icon: fa-clock
  - id: numeros
    label: Los datos JSON parecen incorrectos
    icon: fa-calculator
previous:
  url: /datos.html
  title: Formato de datos
next:
  url: /
  title: Descripción general
---

## No abre la interfaz web
{: #wifi }

Comprueba las credenciales configuradas y abre el puerto serie a `115200 baudios`. Si no se obtiene una IP, conéctate al punto de acceso `HabitaTec` con la contraseña `habitatec123` y visita `http://192.168.4.1`.

## El DHT11 da error
{: #dht }

Revisa la resistencia de 10 kOhm entre VCC y DATA, el GPIO 4, la masa común y la longitud de los cables. Si el módulo ya incluye una resistencia, evita duplicarla sin comprobar el esquema.

La lectura inicial puede tardar unos segundos y el DHT11 puede devolver `NaN` temporalmente. El firmware conserva el último valor válido y registra el error por el puerto serie.

## No aparecen los LEDs

- Comprueba los canales PWM en GPIO 0, 1 y 2.
- Verifica la polaridad y las resistencias de los LEDs.
- Comprueba si el LED está apagado por el mando o por MQTT.
- El modo STROBE o FLASH puede parecer una falla si la iluminación parpadea rápidamente.

## El mando IR no responde

- Confirma que el receptor está en GPIO 3, con 3V3 y GND.
- Comprueba la orientación VCC/GND/OUT del receptor.
- Abre el monitor serie y verifica si aparecen códigos desconocidos.
- Los códigos reconocidos están ligados al mando probado; usa los códigos RAW nuevos para actualizar `irProcesar()`.

## MQTT no conecta

- Configura `MQTT_SERVER` con una IP o nombre resoluble desde el ESP32.
- Comprueba el puerto, el usuario y la contraseña en `secrets.h`.
- Confirma que el ESP32 está en modo estación y no en el punto de acceso.
- El broker debe aceptar credenciales y permitir suscripciones/publicaciones.
- Reinicia el ESP32 después de cambiar el fichero de credenciales.

## Home Assistant no descubre el dispositivo

- Comprueba que Home Assistant usa el mismo broker y las mismas credenciales.
- MQTT Discovery debe estar habilitado en la integración MQTT.
- Espera a que Habitatec publique el estado `online`.
- Reinicia el ESP32 para repetir la publicación de las configuraciones retenidas.

## Los valores parecen antiguos
{: #valores }

La página actualiza `/data` cada 2 segundos. Comprueba que el ESP32 sigue conectado y que la dirección IP no ha cambiado.

## Los datos JSON parecen incorrectos
{: #numeros }

Comprueba el endpoint `/data` directamente en el navegador. Temperatura y humedad son números decimales; luminosidad y componentes RGB son enteros de 0 a 100 o 0 a 255 según el campo.
