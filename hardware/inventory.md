# Inventario de hardware del prototipo

Las fichas compartidas para el proyecto identifican sus componentes y son la
referencia para desarrollar con ellos. Registrar cada modelo con su fuente y
revisión. Si una hoja cubre una familia, anotar la serie y los datos que
dependen de la variante. Usar [Pruebas.md](../Pruebas.md) para las mediciones
del montaje, como consumo, comunicación y calibración.

## ESP32-DevKitV1

- **Función**. Placa de desarrollo que ejecutará el firmware del monitor.
- **Placa**. `ESP32-DevKitV1` de 30 pines. El pinout de trabajo usa el
  diagrama de CIRCUITSTATE para la versión DOIT de dos filas de 15 pines.
- **Evidencia fotográfica**. La imagen frontal aportada muestra dos filas de
  15 pines, un conector micro-USB y botones `EN` y `BOOT`. Se distinguen las
  etiquetas `VIN`, `3V3` y `GND`.
- **Configuración actual**. El proyecto usa `board = esp32dev` y el framework
  Arduino. [platformio.ini](../platformio.ini)
- **Perfil DOIT**. PlatformIO también ofrece `esp32doit-devkit-v1`.
  [Referencia de PlatformIO](https://docs.platformio.org/en/latest/boards/espressif32/esp32doit-devkit-v1.html)

### Referencias de hardware

- **Chip ESP32**. Referencia oficial para las funciones del chip, los GPIO,
  periféricos como ADC, I²C, SPI y UART, y sus características eléctricas.
  [Datasheet de la serie ESP32 (Espressif)](https://documentation.espressif.com/esp32_datasheet_en.pdf)
- **Módulo ESP32-WROOM-32**. El diagrama aportado usa el rótulo `ESP-WROOM-32`.
  La ficha de Espressif describe los pines y límites eléctricos del módulo.
  [Datasheet del ESP32-WROOM-32 (Espressif)](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.pdf)
- **Pinout de la placa de 30 pines**. Vishnu Mohanan, CIRCUITSTATE Electronics,
  20 de diciembre de 2022. Diagrama R0.1 del 17 de diciembre de 2022, con licencia
  CC BY-SA 4.0. Consultado el 9 de diciembre de 2026. Sirve para cotejar
  las etiquetas de los conectores y sus GPIO. [DOIT ESP32 DevKit V1 Wi-Fi Development Board – Pinout Diagram & Arduino Reference](https://www.circuitstate.com/pinouts/doit-esp32-devkit-v1-wifi-development-board-pinout-diagram-and-reference/)
- **Esquema de referencia de la placa de 30 pines**. CIRCUITSTATE publica un
  esquema para estudiar alimentación, USB a UART y los LED. Para alimentar
  por `VIN` se necesita el rango de entrada de la placa completa.
  [Esquema publicado por CIRCUITSTATE](https://www.circuitstate.com/tutorials/getting-started-with-espressif-esp32-wifi-bluetooth-soc-using-doit-esp32-devkit-v1-development-board/#DOIT_ESP32_DevKit_V1_Schematic)

### Pinout de la placa de 30 pines

**Validación documental (9 de diciembre de 2026).** El orden de los 30 pines
coincide con las referencias externas para la versión de dos filas de 15. Los
canales ADC y las restricciones de GPIO se contrastaron con Espressif.
[Pinout 2×15 de openlabbench](https://openlabbench.gwark.dev/pinouts/esp32-devkit-v1/) · [GPIO del ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html#gpio-summary) · [Canales ADC del ESP32](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html#adc)

Vista frontal, con el conector micro-USB abajo. La posición 1 de cada lado
queda más cerca del USB. Para cablear, cotejar la etiqueta y el GPIO con la
placa física. Las funciones de bus que aparecen en la tabla son las del
diagrama de referencia. [Pinout R0.1 de CIRCUITSTATE](https://www.circuitstate.com/pinouts/doit-esp32-devkit-v1-wifi-development-board-pinout-diagram-and-reference/#Pinout_Diagram)

| Posición | Etiqueta izquierda | GPIO izquierdo | Función o nota | Etiqueta derecha | GPIO derecho | Función o nota |
| ---: | --- | --- | --- | --- | --- | --- |
| 1 | `VIN` | — | Entrada de alimentación de la placa | `3V3` | — | Línea de 3,3 V |
| 2 | `GND` | — | Tierra | `GND` | — | Tierra |
| 3 | `D13` | `GPIO13` | `ADC2_CH4` | `D15` | `GPIO15` | `ADC2_CH3`, pin de arranque |
| 4 | `D12` | `GPIO12` | `ADC2_CH5`, pin de arranque | `D2` | `GPIO2` | `ADC2_CH2`, LED del diagrama, pin de arranque |
| 5 | `D14` | `GPIO14` | `ADC2_CH6` | `D4` | `GPIO4` | `ADC2_CH0`, usado para el DS18B20 en banco |
| 6 | `D27` | `GPIO27` | `ADC2_CH7` | `RX2` | `GPIO16` | Recepción UART2 |
| 7 | `D26` | `GPIO26` | `ADC2_CH9`, salida DAC | `TX2` | `GPIO17` | Transmisión UART2 |
| 8 | `D25` | `GPIO25` | `ADC2_CH8`, salida DAC | `D5` | `GPIO5` | `CS` de SPI, pin de arranque |
| 9 | `D33` | `GPIO33` | `ADC1_CH5` | `D18` | `GPIO18` | `SCK` de SPI |
| 10 | `D32` | `GPIO32` | `ADC1_CH4` | `D19` | `GPIO19` | `MISO` de SPI |
| 11 | `D35` | `GPIO35` | `ADC1_CH7`, solo entrada | `D21` | `GPIO21` | `SDA` de I²C |
| 12 | `D34` | `GPIO34` | `ADC1_CH6`, solo entrada, usado por la sonda analógica en el código | `RX0` | `GPIO3` | Recepción UART0, puente USB–UART |
| 13 | `VN` | `GPIO39` | `ADC1_CH3`, solo entrada | `TX0` | `GPIO1` | Transmisión UART0, puente USB–UART |
| 14 | `VP` | `GPIO36` | `ADC1_CH0`, solo entrada | `D22` | `GPIO22` | `SCL` de I²C |
| 15 | `EN` | — | Habilitación y reinicio | `D23` | `GPIO23` | `MOSI` de SPI |

### Cómo elegir pines y configurar el firmware

1. **Partir de la interfaz y los niveles del sensor.** Confirmar su protocolo,
   alimentación y niveles de señal. Usar lógica de 3,3 V en los GPIO y adaptar
   las señales de 5 V antes de conectarlas. Verificar por separado el circuito
   de alimentación, los límites de `VIN` y la capacidad de la línea `3V3` de la
   placa física. [FAQ de hardware (Espressif)](https://docs.espressif.com/projects/esp-faq/en/latest/hardware-related/hardware-design.html#what-is-the-voltage-tolerance-of-gpios-of-esp-chips)
2. **Usar el número de GPIO en Arduino.** Por ejemplo, `D4` es `4`, aunque
   ocupa la posición 5 del lado derecho. Los `GPIO34`, `GPIO35`, `GPIO36` y
   `GPIO39` son solo entradas y carecen de resistencias internas *pull-up* y
   *pull-down*. Para nuevos periféricos, preferir otros pines antes que
   `GPIO2`, `GPIO5`, `GPIO12` y `GPIO15`, cuyos niveles intervienen en el
   arranque. `GPIO0` también interviene en el arranque y se acciona mediante
   `BOOT` en el diseño de referencia. Reservar `GPIO1` y `GPIO3` para UART0
   si se usa el puente USB para programar o depurar. Evitar `GPIO6–11`
   (flash) y comprobar el módulo antes de asignar `GPIO16` o `GPIO17`, que
   pueden estar ocupados por PSRAM. [GPIO del ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html#gpio-summary) · [Pines de arranque](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html#strapping-pins)
3. **Para señales analógicas, preferir ADC1.** Los GPIO ADC1 expuestos aquí
   son `32`, `33`, `34`, `35`, `36` y `39`. ADC2 entra en conflicto con Wi-Fi
   durante la conversión analógica. `GPIO4` se usó como señal digital 1-Wire
   para el DS18B20 y esa restricción de ADC2 se refiere a su uso analógico.
   Verificar el rango de la señal y la atenuación. `analogRead()` devuelve un
   valor crudo. `analogReadMilliVolts()` convierte la lectura a milivoltios.
   La calibración de la variable del sensor sigue siendo independiente.
   [ADC y Wi-Fi (Espressif)](https://docs.espressif.com/projects/esp-faq/en/latest/software-framework/peripherals/adc.html#can-we-use-gpio0-as-the-adc-pin-when-using-esp32-as-a-wi-fi-access-point) · [ADC en Arduino-ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html) · [Pruebas.md](../Pruebas.md)
4. **Configurar el bus según el cableado.** En el perfil genérico, `Wire` usa
   `GPIO21` para `SDA` y `GPIO22` para `SCL` por defecto. Si se elige ese bus,
   declarar los GPIO en la configuración y aplicarlos con `Wire.setPins()`
   antes de `Wire.begin()`. Verificar las resistencias *pull-up* y su tensión,
   incluidas las que pueda traer la placa del sensor. Elegir el bus y su
   velocidad con la documentación del sensor. [I²C en Arduino-ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/i2c.html)
5. **Separar referencias de conexiones del montaje.** `D4` corresponde a la
   prueba del DS18B20 y `D34` a la entrada analógica configurada en el código
   actual. Registrar cada nueva asignación en `hardware/wiring.md` cuando se
   defina el montaje, con etiqueta física, GPIO, función y estado de
   verificación. Comprobar el arranque y una lectura en banco con el sensor
   conectado. [Pruebas.md](../Pruebas.md) · [main.cpp](../src/main.cpp)

### Consumo de la placa

El diagrama rotula un regulador `AMS1117-3.3`, un puente USB a UART `CP2102`,
un LED de alimentación y un LED asociado a `GPIO2`. Verificar los componentes
montados y cómo se alimentan en la unidad física. El regulador tiene consumo
propio mientras está alimentado. El puente USB y los LED también pueden
consumir durante el *deep sleep*, según el circuito y su estado. La cifra de
reposo del ESP32 describe el chip o módulo según la referencia utilizada.
[Guía de medición de Espressif](https://docs.espressif.com/projects/esp-idf/en/release-v5.2/esp32/api-guides/current-consumption-measurement-modules.html) · [Datasheet del CP2102/9](https://www.silabs.com/documents/public/data-sheets/CP2102-9.pdf)

El consumo de la placa completa está pendiente de medir. Registrar corriente
en reposo, durante el muestreo y durante el envío por Wi-Fi. Medir primero la
placa sola y luego el montaje con sensores. Anotar la tensión, la entrada de
alimentación y si el USB está conectado.

## DS18B20

Primer sensor elegido para medir la temperatura del lecho en °C. La ficha
reúne la hoja de datos oficial, el cableado propuesto en `GPIO4`, los tiempos
de conversión y la evidencia de banco. [Ficha del DS18B20](ds18b20/README.md)

## HW-101

Sensor capacitivo de humedad relativa del sustrato con salida analógica. La
ficha proporcionada identifica el `HW-101 V1.2`. La respuesta en vermicompost
queda pendiente de caracterizar.
[Ficha del HW-101](hw-101/README.md)

## MAX13487 TTL a RS-485

Adaptador de 5 V con control automático de dirección. La ficha conserva el
pinout revisado del proveedor y los requisitos de adaptación de nivel hacia
la ESP32. Sirve para conectar la CWT-Soil-THCPH-S. Queda pendiente probar
la comunicación del montaje.
[Ficha del adaptador](max13487/README.md)

## RECOM R-78K-1.0

Dos convertidores DC/DC disponibles. `R-78K5.0-1.0` de 5 V y
`R-78K3.3-1.0` de 3,3 V.
[Ficha del convertidor](recom-r-78k/README.md)

## Conector Tensility 54-00166 y fuentes de pared

Jack de barril para alimentación de baja tensión, compatible con plugs de
5,5 × 2,1 mm. Hay fuentes de 3 V, 5 V y 9 V. La polaridad y la corriente
disponible se comprueban al preparar el montaje. [Entrada de alimentación](power-input.md)

## MQ-4

Sensor de metano Winsen disponible. El calentador requiere 5 V y hace
relevante medir el consumo del montaje durante el reposo del ESP32.
[Ficha del MQ-4](mq-4/README.md)

## ComWinTop CWT-Soil-THCPH-S

Sonda disponible para medir temperatura, humedad, conductividad eléctrica y
pH del sustrato. Usa Modbus RTU sobre RS-485. Quedan por probar la comunicación
con la ESP32 y la respuesta en vermicompost. [Ficha de la sonda](cwt-soil-thcph-s/README.md)
