# RECOM R-78K-1.0 — Convertidores de alimentación

Hay dos convertidores disponibles de la serie `R-78K-1.0`, uno de 5 V y otro
de 3,3 V. RECOM especifica 3,3 V nominales para la versión indicada como
«3 V». Ambos son reductores DC/DC de salida fija, masa común y encapsulado
SIP3.

## Modelos disponibles

RECOM Power GmbH, hoja técnica de la serie `R-78K-1.0`, rev. 6-2025,
consultada el 9 de diciembre de 2026. La tabla de selección de la p. 1 fija
el rango de entrada por modelo. [Hoja de datos oficial](https://recom-power.com/pdf/Innoline/R-78K-1.0.pdf)

| Modelo | Entrada especificada | Salida nominal | Posible uso en el prototipo |
| --- | --- | --- | --- |
| `R-78K5.0-1.0` | 6,5 a 36 V CC | 5,0 V | Alimentar el [módulo MAX13487](../max13487/README.md) desde una fuente de mayor tensión. La alimentación de la DevKit por esa misma línea depende de confirmar su entrada de 5 V y el circuito USB. |
| `R-78K3.3-1.0` | 4,5 a 36 V CC | 3,3 V | Generar una línea de 3,3 V. La conexión a `3V3` de la DevKit depende de verificar su circuito de alimentación y evitar fuentes en paralelo. |

La corriente máxima de salida indicada para estas variantes es 1 A, sujeta
a las curvas de reducción por temperatura y tensión de entrada. Las patas
son `1 = +VIN`, `2 = GND` y `3 = +VOUT`. Confirmar la orientación en el dibujo
del fabricante antes de cablear (p. 7).

## Consumo y pruebas del montaje

- La hoja indica hasta **1 mA de corriente en reposo del convertidor** en su
  tabla de características (p. 2). Para estimar autonomía, medir desde la
  entrada cuánto consume el montaje durante *deep sleep*, muestreo y Wi-Fi.
  Incluir el regulador de la placa, los LED y el MAX13487 cuando esté alimentado.
- Verificar que la fuente permanezca dentro del rango de entrada de la
  variante durante toda la operación. Medir la salida antes de conectar las
  cargas y comprobar que se mantiene estable al transmitir por Wi-Fi. Cotejar
  los requisitos de la placa y los dispositivos con sus fichas.
- Registrar en [Pruebas.md](../../Pruebas.md) el código del convertidor, la
  tensión de entrada, la tensión de salida, la carga y el consumo medido.
