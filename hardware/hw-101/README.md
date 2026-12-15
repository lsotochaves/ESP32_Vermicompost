# HW-101 — Humedad relativa del sustrato

Sonda capacitiva seleccionada para el prototipo. La portada del documento de
Shenzhen Haiwang Sensor Co., Ltd. identifica el modelo como `HW-101 V1.2`.
El nombre del archivo menciona `V1.0`. Para citar la revisión, usar `V1.2`,
tal como aparece en la portada.

## Especificaciones de la fuente

Referencia consultada el 9 de diciembre de 2026. La paginación corresponde al
PDF proporcionado. Fecha de publicación pendiente de confirmar.
[Shenzhen Haiwang Sensor, HW-101 HW-moisture sensor V1.2 Specification](https://www.datocms-assets.com/28969/1662716326-hw-101-hw-moisture-sensor-v1-0.pdf)

| Dato | Especificación documentada | Página |
| --- | --- | --- |
| Principio de medida | Sensor capacitivo de humedad relativa del suelo o sustrato | 2, 4 |
| Alimentación | 3,3 a 5,5 V CC | 2 |
| Salida | Analógica, 0 a 3,0 V CC. La ficha indica que disminuye al aumentar la humedad. | 2–4 |
| Conector | `PH2.54-3P`, según la nomenclatura de la ficha | 2 |
| Dimensiones | 98 × 23 mm | 2 |

Quedan pendientes el consumo en el montaje, el tiempo de estabilización tras
encender y la caracterización de repetibilidad y exactitud en vermicompost.

## Conexión propuesta con la ESP32-DevKitV1

Las conexiones se indican por función. Confirmar el orden y marcado de los
conductores en la unidad física. El esquema del PDF usa un Arduino Uno.

| Señal del HW-101 | Conexión prevista |
| --- | --- |
| Alimentación | Línea `3V3` de la placa una vez comprobada la tensión en la sonda |
| Tierra | `GND` común |
| Salida analógica | `D34` (`GPIO34`, `ADC1_CH6`) tras verificar la tensión de salida |

`GPIO34` es la entrada ya configurada en el firmware y pertenece a ADC1.
Medir la salida con un multímetro antes de conectarla al GPIO. Elegir y
registrar una atenuación que cubra el rango observado y comprobar que el ADC
responde sin saturarse. En Arduino-ESP32, la resolución y la atenuación son
ajustes distintos. [Pinout de la placa](../inventory.md#pinout-de-la-placa-de-30-pines) · [ADC en Arduino-ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html#analogsetpinattenuation)

## Calibración y significado de la lectura

1. Hacer la caracterización eléctrica con la misma placa, alimentación y
   configuración del ADC que se usarán en el montaje. Registrar lecturas
   crudas y, si se mide, la tensión de salida.
2. Establecer dos referencias iniciales con el método de la ficha (pp. 3–4).
   Medir en aire y después con la zona sensible en agua a una profundidad
   marcada. Respetar la línea de inmersión de la unidad y mantener secos el
   conector y la electrónica. Comprobar que la lectura seca supera a la húmeda.
3. Repetir las mediciones en vermicompost a profundidad y compactación
   controladas. Conservar el identificador de la sonda, el procedimiento,
   las lecturas crudas, las condiciones y los valores de referencia.

El índice relativo de 0 a 100 indica la posición entre los dos puntos de
referencia elegidos. Para reportar un contenido de agua en unidades físicas,
queda por caracterizarlo con un método de referencia independiente en el
vermicompost. La ficha advierte que la profundidad y la compactación afectan
la respuesta (p. 4).

## Estado en el firmware

El [controlador analógico existente](../../lib/Sensors/SoilMoistureAnalog.cpp)
lee a 12 bits y convierte dos valores de referencia en un índice de 0 a 100.
La [configuración actual](../../src/main.cpp) usa `GPIO34`, `dryRaw = 3200` y
`wetRaw = 1200`. Esas constantes son valores actuales del código. Su
validación para el HW-101 queda pendiente. Los valores `520` y `260` de la
ficha son ejemplos del Arduino Uno y se deben sustituir por mediciones del
montaje con ESP32.

Registrar en [Pruebas.md](../../Pruebas.md) los resultados de verificar la
alimentación, el rango de salida, las referencias seca y húmeda, y la
repetibilidad en el sustrato antes de fijar umbrales de operación.
