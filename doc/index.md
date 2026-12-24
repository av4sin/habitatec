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
| <i class="fa-solid fa-tag" aria-hidden="true"></i> **Versión** | 3.0 |
| <i class="fa-solid fa-calendar" aria-hidden="true"></i> **Última actualización** | 24 de diciembre de 2026 |
| <i class="fa-solid fa-satellite-dish" aria-hidden="true"></i> **Para qué sirve** | Medir el ambiente, controlar iluminación RGB y consultar los datos desde una interfaz web. |
{: .data-table }

## Novedades de la versión 3.0

- Sustituye el acceso BLE por una interfaz web a través de Wi-Fi.
- Añade sensor de luminosidad LDR y modo de brillo automático.
- Añade control RGB por mando infrarrojo, con efectos FADE, STROBE, FLASH y arcoíris.
- Guarda el modo, el color y el brillo en la memoria del ESP32.
- Crea automáticamente el punto de acceso `HabitaTec` si no puede conectarse a una red.

La [wiki de la versión 2.3.2](/habitatec/v2.3.2.html) sigue disponible como archivo histórico.
