---
layout: manual
title: Formato de datos
section: Funcionamiento
description: El servidor web devuelve las lecturas ambientales y el estado de iluminación en JSON.
permalink: /datos.html
toc:
  - id: datos
    label: Endpoint JSON
    icon: fa-brackets-curly
  - id: resumen
    label: Resumen
    icon: fa-list-check
previous:
  url: /ble.html
  title: Conectividad
next:
  url: /problemas.html
  title: Solución de problemas
---

## Endpoint JSON
{: #datos }

Haz una petición `GET` a `/data`. La respuesta contiene objetos de temperatura, humedad, luminosidad y estado RGB.

```json
{
  "temperatura": 25.0,
  "humedad": 50.0,
  "luminosidad": 62,
  "rojo": 255,
  "verde": 80,
  "azul": 0,
  "modo": "Fijo",
  "estado": "Encendido"
}
```

| Campo | Tipo | Significado |
| --- | --- | --- |
| `temperatura` | decimal | Grados Celsius. |
| `humedad` | decimal | Porcentaje relativo. |
| `luminosidad` | entero | Porcentaje calculado desde el LDR. |
| `rojo`, `verde`, `azul` | entero | Componentes RGB de 0 a 255. |
| `modo` | texto | Fijo, FADE, Arcoiris, STROBE, FLASH o BRILLO AUTOMATICO. |
| `estado` | texto | `Encendido` o `Apagado`. |

El endpoint `/data` no incluye el brillo actual ni el estado del punto de acceso; el servidor solo publica los campos mostrados arriba.

## Resumen
{: #resumen }

La página web consulta `/data` cada 2 segundos. El servidor no usa autenticación y debe mantenerse dentro de una red de confianza.
