---
layout: manual
title: Habitatec
section: Bienvenido
description: Hub ambiental e iluminación RGB para ESP32 con sensores, Wi-Fi y control por IR.
permalink: /
toc:
  - id: ficha
    label: Ficha del proyecto
    icon: fa-circle-info
next:
  url: /montaje.html
  title: Montaje eléctrico
---

<div id="ficha"></div>

| | |
| --- | --- |
| <i class="fa-solid fa-user" aria-hidden="true"></i> **Autor** | av4sin |
| <i class="fa-solid fa-tag" aria-hidden="true"></i> **Versión** | 3.1.2 |
| <i class="fa-solid fa-calendar" aria-hidden="true"></i> **Última actualización** | 28 de diciembre de 2026 |
| <i class="fa-solid fa-satellite-dish" aria-hidden="true"></i> **Para qué sirve** | Medir el ambiente, controlar iluminación RGB y consultar los datos desde una interfaz web. |
{: .data-table }

## Funciones principales

- Sustituye el acceso BLE por una interfaz web a través de Wi-Fi.
- Añade sensor de luminosidad LDR y modo de brillo automático.
- Añade control RGB por mando infrarrojo, con efectos FADE, STROBE, FLASH y arcoíris.
- Añade MQTT y entidades de sensores y iluminación para Home Assistant.
- Guarda el modo, el color y el brillo en la memoria del ESP32.
- Crea automáticamente el punto de acceso `HabitaTec` si no puede conectarse a una red.

## Componentes necesarios

- ESP32 compatible con 3.3 V.
- DHT11 con resistencia pull-up de 10 kOhm.
- LDR y divisor resistivo.
- Receptor IR.
- LEDs RGB y resistencias apropiadas.
- Alimentación estable y cables de conexión.
- Broker MQTT opcional.

Las conexiones completas se encuentran en [Montaje eléctrico](/habitatec/montaje.html).

La [wiki de la versión 2.3.2](/habitatec/v2.3.2.html) sigue disponible como archivo histórico.
