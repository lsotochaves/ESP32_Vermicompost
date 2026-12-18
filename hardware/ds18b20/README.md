# DS18B20 — Temperatura del lecho

Primer sensor elegido para el prototipo. El DS18B20 es un termómetro digital
1-Wire. La referencia del componente es Maxim Integrated, hoy Analog Devices.

## Especificaciones del componente

Fuente primaria consultada el 9 de diciembre de 2026. Los números de página
corresponden a la revisión 6, julio de 2019, documento 19-7487.
[Hoja de datos oficial del DS18B20](https://www.analog.com/media/en/technical-documentation/data-sheets/ds18b20.pdf)

| Dato | Especificación del fabricante | Página |
| --- | --- | --- |
| Variable y rango | Temperatura de −55 a +125 °C | 1–2 |
| Error del termómetro | ±0,5 °C entre −10 y +85 °C. Consultar los límites para el resto del rango y la nota 3 del fabricante. | 2 |
| Alimentación local (`VDD`) | 3,0 a 5,5 V. Para el montaje con ESP32 se propone usar 3,3 V. | 2, 7 |
| Bus | 1-Wire mediante `DQ` de drenador abierto, con resistencia externa de *pull-up*. Código ROM de 64 bits por dispositivo. | 4, 7–8, 10 |
| Corriente del componente | Hasta 1,5 mA en conversión, especificado a `VDD` = 5 V. En espera, 0,75 µA típicos y 1 µA máximo hasta +70 °C, según las condiciones de la tabla. | 2 |

| Resolución | Paso (°C) | Tiempo máximo de conversión (ms) |
| ---: | ---: | ---: |
| 9 bits | 0,5 | 93,75 |
| 10 bits | 0,25 | 187,5 |
| 11 bits | 0,125 | 375 |
| 12 bits | 0,0625 | 750 |

Los pasos de resolución y los tiempos máximos provienen de las páginas 3 y 5.
Usar el tiempo de conversión de la resolución elegida al planificar una ventana
de muestreo. La resolución del registro y el error de medición son propiedades
distintas.

## Conexión propuesta con la ESP32-DevKitV1

Conexión para alimentación local de tres hilos.

| Señal del DS18B20 | Conexión prevista |
| --- | --- |
| `VDD` | Riel de 3,3 V del RECOM en el [montaje conjunto](../guia%20de%20conexiones.md) |
| `DQ` | `D4` (`GPIO4`), con resistencia de 4,7 kΩ entre `DQ` y el mismo riel de 3,3 V |
| `GND` | Tierra común con la placa |

La conexión se basa en la figura 7 (p. 7). `D4` es el pin registrado en la
bitácora de banco y está identificado en el [pinout de la placa](../inventory.md#pinout-de-la-placa-de-30-pines).
La numeración de las patas depende del encapsulado (pp. 1 y 4). Si se usa una
sonda cableada, confirmar qué conductor corresponde a cada señal con la ficha
de esa unidad. La hoja del chip carece de especificaciones sobre los colores
del cable y la estanqueidad de la sonda. La alimentación parásita requiere un
*pull-up* fuerte durante la conversión (p. 7).

## Firmware, pruebas y verificación

- El [controlador](../../lib/Sensors/TemperatureDS18B20.cpp) utiliza `OneWire`
  y `DallasTemperature`, está configurado a 12 bits y lee el dispositivo de
  índice cero. Para varios DS18B20 en el bus, asociar el código ROM de cada
  dispositivo con su `sensorId` del proyecto.
- Esperar a que termine una conversión nueva antes de aceptar la lectura.
  Al encender el sensor, el registro de temperatura parte de +85 °C (p. 6).
  Reportar una desconexión o lectura fallida como fallo de adquisición.
- La [bitácora de banco](../../Pruebas.md#ds18b20--sensor-de-temperatura) registra
  respuesta al calentamiento, reconexión y un ciclo de lectura tras *deep sleep*.
  [main.cpp](../../src/main.cpp) activa la [prueba conjunta por WiFi](../../hardware_tests/test_cwt_temp_moist.cpp)
  con el DS18B20 en D4. El ciclo alternativo con sueño profundo lo deja desactivado.
- **Verificación pendiente.** Comparar la sonda con un termómetro de referencia
  en el rango de uso y registrar la unidad ensayada, el método y las diferencias
  observadas. Los ensayos funcionales existentes no cuantifican la exactitud.
