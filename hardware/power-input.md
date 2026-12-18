# Entrada de alimentación del prototipo

## Conector Tensility 54-00166

Conector hembra de barril para la entrada de baja tensión. Tensility
especifica un plug compatible de **5,5 mm exterior × 2,1 mm interior**, montaje
en PCB de orificio pasante y en ángulo recto, y un contacto conmutado interno.
La hoja indica máximos de 48 V y 6 A, con la condición de acoplar sin carga.
La capacidad del conjunto depende también del cable, la fuente y el montaje.
[Tensility 54-00166, plano rev. A del 25 de julio de 2019, pp. 1–2](https://tensility.s3.us-west-2.amazonaws.com/uploads/pdffiles/54-00166.pdf)

La dimensión del conector identifica el acoplamiento mecánico. Confirmar la
polaridad de cada fuente por su etiqueta y en la salida de baja tensión.
Para cablear el jack, identificar el contacto central, el exterior y el
contacto conmutado con el esquema de la p. 1 y una prueba de continuidad
con el circuito sin alimentación.

En el jack probado, la patilla central es `GND` y la más alejada de la boca
del jack es el positivo. La tercera patilla es el contacto conmutado y se
deja libre. El adaptador de 9 V entregó **+9,5 V CC** en su salida.

## Fuentes disponibles

Hay una fuente de pared de 120–240 V a 9 V y fuentes de 3 V y 5 V. Para usar
las conexiones de la tabla, verificar que la salida sea CC regulada y que la
corriente nominal, la polaridad y la clavija sean adecuadas para la carga.

| Salida informada | Uso posible |
| --- | --- |
| 5 V | Alimentar el [MAX13487](max13487/README.md) directamente si la fuente sostiene su carga. Para la DevKit, usar la entrada USB compatible o una entrada de 5 V verificada para la variante física. |
| 9 V | Generar 5 V con el `R-78K5.0-1.0` (entrada de 6,5–36 V CC) o 3,3 V con el `R-78K3.3-1.0` (entrada de 4,5–36 V CC). Ambos convertidores están disponibles. [Ficha de los RECOM](recom-r-78k/README.md) |
| 3 V | Reservarla para cargas compatibles con esa tensión. El [HW-101](hw-101/README.md) requiere al menos 3,3 V y el [MAX13487](max13487/README.md) requiere 5 V. |

Para las primeras pruebas, priorizar la fuente de 5 V si se confirma la
salida regulada y la corriente disponible. Seleccionar una sola vía de
alimentación para la DevKit y mantener el jack en el lado de baja tensión
del adaptador de pared. Verificar tensión y polaridad antes de conectar
cargas. Medir la tensión con la carga de arranque y Wi-Fi y documentar los
resultados en [Pruebas.md](../Pruebas.md).
