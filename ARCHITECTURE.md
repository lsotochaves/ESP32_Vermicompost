# Vermicompost Monitor — Arquitectura de firmware

El monitor usa una sola imagen de firmware para ESP32 con PlatformIO y Arduino.
El prototipo explora cómo adquirir lecturas, transmitirlas por lotes y usar
*deep sleep* entre ciclos. La política de adquisición, envío y sueño está abierta.

La compilación predeterminada activa `TEST_CWT` en [`src/main.cpp`](src/main.cpp).
El [diagnóstico de la CWT](hardware_tests/test_cwt.cpp) consulta únicamente
esa sonda cada segundo y muestra el resultado por WiFi y por serie.
La [prueba conjunta](hardware_tests/test_cwt_temp_moist.cpp) (`TEST_CWT_TEMP_MOIST`)
consulta cada dos segundos la CWT (ID 1), el DS18B20 (ID 2) y el HW-101
(ID 3). Sirve la última muestra por HTTP en la red WiFi local mediante
[`MonitorWeb.h`](hardware_tests/MonitorWeb.h). El ciclo con memoria RTC,
transporte por lotes y sueño profundo descrito abajo queda desactivado en esta prueba.

## Requisitos del prototipo

Esta sección define el comportamiento esperado. Las diferencias con la
implementación actual se registran en «Correcciones pendientes en el firmware».

- Medir la temperatura del lecho, la temperatura y humedad relativa ambientales,
  y la humedad y conductividad eléctrica del sustrato. La CWT-Soil-THCPH-S
  también mide temperatura del sustrato y pH. En banco se evaluará qué lecturas
  se incorporarán. [Ficha de la sonda](hardware/cwt-soil-thcph-s/README.md)
- Aislar y reportar los fallos de cada sensor para que los demás sigan midiendo.
- Conservar las lecturas en memoria RTC entre despertares. Conservar el lote
  ante un fallo de envío y retirarlo solo tras confirmar su entrega. Reportar
  cuando el búfer esté lleno y rechace lecturas.
- Verificar las medidas antes de usarlas para evaluar el sustrato y registrar
  la calibración cuando corresponda. La exactitud requerida, los rangos de
  operación y la retención ante cortes de energía siguen por definir.

## Contrato de datos

El contrato describe el significado de los datos. El tipo `Reading` actual
cubre la identidad, el valor y el tiempo de muestreo. El estado de la lectura y
la referencia de calibración siguen pendientes de implementación.

| Elemento | Significado |
| --- | --- |
| `sensorId` | Identifica la unidad física que produjo la lectura. Se mantiene entre despertares y se comparte entre las métricas de un mismo sensor. |
| `metricId` | Identifica qué se midió. La temperatura del lecho y la ambiental se deben distinguir aunque compartan unidad. Los IDs internos actuales están en [`Reading.h`](include/core/Reading.h). |
| Valor y unidad | Temperatura en °C y humedad relativa ambiental en % HR. La salida analógica actual es un índice de humedad de 0 a 100 entre dos referencias. La CWT-Soil-THCPH-S reporta conductividad en µS/cm. Quedan por definir los métodos de referencia para las mediciones del sustrato y la base de la escala de humedad de la sonda. |
| Tiempo de muestreo | Actualmente se estima en segundos desde el arranque a partir del sueño programado. Se debe indicar esa referencia al transmitirlo. La hora UTC queda pendiente. |
| Estado y calibración | Distinguir una lectura válida de una lectura ausente por fallo o de un valor sin calibrar cuando esta sea necesaria. Reservar el valor cero para una medición real. Identificar la calibración aplicada cuando corresponda. |

El envío previsto agrupa lecturas de un mismo nodo en un lote. Antes de
implementar el envío, definir el formato serializado, los nombres de campos,
la codificación de los estados y el criterio de confirmación del lote. Añadir
un ejemplo de mensaje cuando se tomen esas decisiones.

## Responsabilidades

| Componente | Responsabilidad |
| --- | --- |
| [`src/main.cpp`](src/main.cpp) | Configura los dispositivos, los registra explícitamente y coordina un ciclo de despertar. |
| [`Scheduler`](lib/Scheduler/Scheduler.cpp) | En el firmware actual decide cuándo intentar un envío y calcula cuánto dormir. Conserva el estado de planificación en RTC. |
| [`PowerManager`](lib/Scheduler/PowerManager.cpp) | Configura el temporizador y ejecuta el *deep sleep*. |
| [`SensorManager`](lib/SensorManager/SensorManager.cpp) | Inicializa y recorre la lista de sensores registrados mediante `ISensor`. |
| [`lib/Sensors/`](lib/Sensors/) | Aloja los controladores. Cada uno maneja la comunicación y la interpretación propias de su dispositivo. |
| [`include/core/`](include/core/) | Define `ISensor`, `Reading`, el catálogo de métricas y los contratos de bus y transporte. |
| [`RtcDataStore`](lib/DataStore/RtcDataStore.cpp) | Acumula lecturas entre despertares en un búfer de capacidad fija. Un corte de alimentación pierde ese contenido. |
| [`lib/Transport/`](lib/Transport/) | Es el punto de integración para enviar lotes. La implementación de Wi-Fi y MQTT sigue pendiente. |

## Ciclo de adquisición en exploración

Un ciclo candidato consiste en despertar, tomar lecturas, intentar enviar un
lote y volver a dormir. Se puede explorar un número configurable de rondas de
lectura o un período de muestreo durante el cual se tomen varias lecturas. Las
rondas y el período también se pueden combinar.

Quedan por definir la cantidad de rondas, la duración de la ventana de
muestreo, el intervalo entre lecturas, cuándo enviar y cuánto dormir. Todos
son parámetros o decisiones del prototipo por probar.

El ciclo alternativo toma una muestra por despertar y programa el envío con un
intervalo aparte. Se conserva como referencia de implementación mientras se
prueban las opciones de adquisición.

## Registro de sensores

Crear cada controlador en `main.cpp` con su configuración y registrarlo con
`sensors.add(&sensor)`. Cada unidad física tiene un `sensorId` propio. Su
controlador devuelve una o varias lecturas con ese mismo ID y un `metricId`
distinto para cada variable. El sensor ambiental se registra una vez para
temperatura y humedad. Al integrar la CWT-Soil-THCPH-S, registrarla
una vez y emitir una lectura por cada variable validada para el prototipo.

Las pruebas de banco se mantienen en `hardware_tests/` y sus resultados se
anotan en [Pruebas.md](Pruebas.md). El DS18B20 ya tiene controlador y pruebas
documentadas. El ciclo alternativo registra actualmente `SoilMoistureAnalog`
y tiene desactivado el registro del DS18B20.

## Documentación física y calibración

- Registrar cada dispositivo en el [inventario de hardware](hardware/inventory.md).
  Usar el modelo y las especificaciones de la ficha aportada para ese
  componente. Registrar los datos no especificados y las pruebas de banco
  con su alcance concreto.
  Para asignar pines, consultar el pinout y las reglas de selección del
  inventario antes de configurar el montaje.
- La [guía de conexiones](hardware/guia%20de%20conexiones.md) incluye el diagrama,
  conectores, pines y GPIO, alimentación, tierra, niveles lógicos, buses y
  componentes de interfaz que estén confirmados. Indicar si cada conexión se
  verificó en banco o todavía está prevista.
- Un SVG junto a la guía facilitará el montaje y la revisión
  visual de conexiones, alimentación compartida y buses. Empezar por el
  cableado verificado, con etiquetas legibles y revisión del montaje. Si se
  crea con un editor de diagramas, conservar también el archivo editable.
  La tabla de cableado seguirá siendo la referencia para consultar valores y
  fuentes. Actualizarla junto con el SVG cuando cambie el montaje.
- Mantener el procedimiento de calibración o verificación en la ficha del
  sensor. Registrar las observaciones y los coeficientes por unidad, con fecha,
  referencia y condiciones del ensayo. Para la sonda de sustrato, registrar
  también el material ensayado cuando afecte la medida.

Para fallos y conversiones, priorizar pruebas de lógica sin hardware y pruebas
de banco para el comportamiento físico.

## Correcciones pendientes en el ciclo con sueño profundo

1. El transporte de prueba devuelve éxito sin transmitir. Actualmente
   `main.cpp` puede vaciar el búfer con ese resultado. Conservar los datos
   cuando el transporte esté incompleto o falle.
2. `SensorManager` descarta el resultado de `begin()`. Omitir y reportar los
   sensores que fallen al inicializar, y continuar con los demás.
3. La configuración de la sonda analógica usa un ID de métrica como ID de
   dispositivo. Asignar un ID propio a cada unidad registrada.
4. `main.cpp` ignora los rechazos del búfer RTC lleno. Reportar los rechazos y
   revisar la capacidad al agregar sensores que producen varias lecturas.
