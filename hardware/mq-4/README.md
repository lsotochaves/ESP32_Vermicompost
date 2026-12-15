# MQ-4 — Sensor de metano

MQ-4 de Zhengzhou Winsen Electronics, disponible para evaluar la respuesta a
metano en el aire cerca del lecho. La ficha de Winsen describe el sensor
semiconductor de seis patas. Si se usa montado en una placa, consultar además
el circuito de esa placa para su alimentación y salida.

## Especificaciones y fuentes

Referencias consultadas el 9 de diciembre de 2026. La tabla indica la revisión
de cada especificación cuando las cifras difieren.
[Winsen MQ-4 v1.4, 10 de marzo de 2015](https://www.winsen-sensor.com/d/files/semiconductor/mq-4.pdf#page=3) · [Winsen MQ-4 v1.7, 22 de enero de 2024](https://www.winsen-sensor.com/d/files/manual/mq-4.pdf#page=3)

| Dato | Especificación según Winsen | Referencia |
| --- | --- | --- |
| Gas objetivo y rango publicado | Metano (CH₄), 300–10 000 ppm | Tabla 1, ambas revisiones |
| Alimentación del calentador (`VH`) | 5,0 ± 0,1 V. Para el prototipo se evaluará una fuente de CC regulada. | Tabla 1, ambas revisiones |
| Potencia del calentador | Hasta 950 mW en v1.4 y hasta 1 W en v1.7. Aproximadamente 200 mA a 5 V como presupuesto inicial del calentador. | Tabla 1, por revisión |
| Circuito de medición | El circuito de ensayo usa `VC` de 5,0 ± 0,1 V CC y mide la tensión sobre la resistencia de carga `RL`. | Tabla 1 y figura 2, ambas revisiones |
| Señal del circuito de ensayo | 2,5–4,0 V a 5 000 ppm de metano en las condiciones de ensayo. Dimensionar la entrada del ADC según el máximo posible del montaje. | Tabla 1, ambas revisiones |
| Precalentamiento | Al menos 48 horas en v1.7, bajo las condiciones de caracterización. El manual también da tiempos de acondicionamiento según el almacenamiento. | V1.7, tablas 1 y 2 |

## Integración eléctrica y energética

- Para el componente de seis patas, el calentador usa las patas `2` y `5`.
  Los electrodos de medición son los pares `1`–`3` y `4`–`6`, unidos
  internamente por pares. Cotejar la orientación con las figuras 1 y 8, y
  usar el circuito de ensayo de la figura 2 como referencia. Si es una placa
  comercial, identificar sus bornes, tensión de alimentación y etapas de
  salida sobre la unidad física. [Manual de Winsen v1.7](https://www.winsen-sensor.com/d/files/manual/mq-4.pdf)
- Alimentar el calentador desde una línea de 5 V con capacidad suficiente.
  Para la salida analógica, dimensionar la adaptación de tensión con margen
  para todo el rango posible, y comprobarla antes de conectar el GPIO. Elegir
  una entrada ADC1 libre y documentar la atenuación. `GPIO34` ya está previsto
  para el HW-101. [Entrada de alimentación](../power-input.md) · [Pinout ESP32](../inventory.md#pinout-de-la-placa-de-30-pines)
- Para el primer ensayo, evaluar el MQ-4 con alimentación de pared y medir
  la corriente desde la fuente. Si se evalúa encenderlo por ciclos, medir el
  tiempo de estabilización después de los cortes previstos. El *deep sleep*
  del ESP32 y el estado de alimentación del calentador son decisiones
  separadas. Incluir la energía del calentador si permanece encendido.

## Interpretación y pruebas

- Registrar primero la señal analógica o la resistencia calculada junto con
  el tiempo de calentamiento y las condiciones del aire. Para publicar ppm,
  hacer una calibración con referencias de metano de concentración conocida
  en condiciones controladas y verificar la respuesta en el rango de uso.
- Las curvas de Winsen muestran respuesta a otros gases e influencia de la
  temperatura y humedad. El manual también advierte sobre condensación,
  salpicaduras y gases corrosivos. Evaluar la ubicación sobre el lecho y
  documentar las condiciones. [Manual de Winsen v1.7, figuras 3–4 y precauciones](https://www.winsen-sensor.com/d/files/manual/mq-4.pdf)
- Anotar en [Pruebas.md](../../Pruebas.md) el consumo, el tiempo de
  estabilización, el rango eléctrico observado y la repetibilidad antes de
  agregar una métrica de CH₄ al firmware.
