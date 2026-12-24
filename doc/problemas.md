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

## Los valores parecen antiguos
{: #valores }

La página actualiza `/data` cada 2 segundos. Comprueba que el ESP32 sigue conectado y que la dirección IP no ha cambiado.

## Los datos JSON parecen incorrectos
{: #numeros }

Comprueba el endpoint `/data` directamente en el navegador. Temperatura y humedad son números decimales; luminosidad y componentes RGB son enteros de 0 a 100 o 0 a 255 según el campo.
