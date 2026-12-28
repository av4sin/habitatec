---
layout: manual
title: Montaje eléctrico
section: Primeros pasos
description: Conecta sensores, receptor IR y canales RGB al ESP32.
permalink: /montaje.html
toc:
  - id: conexiones
    label: Conexiones
    icon: fa-plug
  - id: comprobacion
    label: Comprobación rápida
    icon: fa-circle-check
previous:
  url: /
  title: Descripción general
next:
  url: /puesta-en-marcha.html
  title: Puesta en marcha
---

<div class="notice" id="conexiones"><div class="notice-title">Haz las conexiones con el ESP32 apagado</div>La resistencia funciona como pull-up: mantiene DATA en un nivel estable cuando el sensor no está transmitiendo.</div>

## Conexiones

| Elemento | Conectar a | Notas |
| --- | --- | --- |
| DHT11 VCC | ESP32 3V3 | Alimentación recomendada. |
| DHT11 GND | ESP32 GND | La masa debe ser común. |
| DHT11 DATA | GPIO 4 (`D4`) | Es el pin definido por `DHT_DATA_PIN`. |
| Resistencia | Entre VCC y DATA | 10 kOhm, pull-up. |
| Receptor IR OUT | GPIO 3 (`D3`) | Alimentación a 3V3 y masa común. |
| LDR | GPIO 5 (`D5`) | Entrada analógica con divisor resistivo adecuado. |
| LED RGB rojo | GPIO 0 (`D0`) | Canal PWM rojo. |
| LED RGB verde | GPIO 1 (`D1`) | Canal PWM verde. |
| LED RGB azul | GPIO 2 (`D2`) | Canal PWM azul. |
| LED integrado | GPIO 21 | Indicador opcional de conexión Wi-Fi. |

## Divisor resistivo del LDR

El firmware interpreta la entrada de 12 bits del GPIO 5. Para usar una configuración típica con LDR:

1. Conecta un extremo del LDR a `3V3`.
2. Conecta el otro extremo a `D5` y a una resistencia fija hacia `GND`.
3. Una resistencia fija inicial de 10 kOhm es un buen punto de partida.
4. Ajusta el divisor si, con mucha luz, `Luminosidad` no alcanza el rango alto.

No uses la salida de un LDR directamente sin un divisor resistivo hacia GND.

## LEDs RGB

El firmware usa tres canales PWM independientes. Comprueba si tu módulo tiene cátodo o ánodo común:

- **Cátodo común:** conecta el cátodo a GND y las patillas R, G y B a resistencias y GPIO.
- **Ánodo común:** conecta el ánodo a la alimentación adecuada y usa los GPIO para controlar los canales con la lógica de la placa.
- Protege cada canal con una resistencia entre el GPIO y el LED.
- No uses el GPIO para alimentar directamente tiras o varios LEDs de alta potencia.

Para tiras RGB de 12 V o 5 V usa un controlador compatible y una alimentación separada con masa común.

## Receptor IR

Conecta `VCC` a 3V3, `GND` a GND y `OUT/DATA` a GPIO 3. Comprueba el sentido de los pines en tu módulo; algunos receptores tienen el orden GND, VCC y OUT.

## Lista de comprobación

- Alimentación estable de 3.3 V para la placa.
- Masa común en todos los módulos.
- DHT11 con pull-up de 10 kOhm entre VCC y DATA.
- DHT11 nunca a 5 V si el módulo no admite esa tensión.
- Pins ADC y PWM del modelo ESP32 utilizados correctamente.
- LEDs protegidos por resistencias.
- Sin cortocircuitos debajo de la placa o la protoboard.

## Comprobación rápida
{: #comprobacion }

1. Confirma que VCC no está conectado a 5 V.
2. Comprueba que la resistencia une VCC y DATA, no DATA y GND.
3. Verifica la masa común entre sensor y placa.
4. Deja el sensor con cables cortos mientras haces la primera prueba.
