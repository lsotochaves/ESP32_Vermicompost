# MAX13487 — Adaptador UART a RS-485

Módulo disponible para conectar la ESP32 a la sonda CWT-Soil-THCPH-S por
RS-485. El proveedor identifica el módulo como `TTL485 V2.0`, SKU
`MOD-MAX13487-RS485`.

## Fuentes y especificaciones

- **Módulo.** NZN Electronics, ficha técnica rev. 1.1 del 14 de octubre de
  2026, p. 1, consultada el 9 de diciembre de 2026. Esta revisión corrige el
  sentido de `RXD` y `TXD` respecto a la rev. 1.0.
  [Ficha técnica del módulo](https://cdn.shopify.com/s/files/1/0664/6127/0112/files/MAX13487-TTL-RS485-AutoDirection-Module-Datasheet-v2.pdf)
- **Circuito integrado.** Analog Devices, `MAX13487E/MAX13488E`, rev. 3.
  El `MAX13487E` admite hasta 500 kbps. Su rango de alimentación especificado
  es de 4,75 a 5,25 V (pp. 2–3).
  [Hoja de datos del transceptor](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX13487E-MAX13488E.pdf)

Según NZN, el módulo requiere **5 V CC regulados** y convierte UART a un bus
RS-485 diferencial de dos hilos, semidúplex. El circuito cambia de sentido
automáticamente. El lado UART y el bus comparten referencia eléctrica. El
puente `120_S` habilita una terminación de 120 Ω. Aplicar esa terminación solo
si el módulo está en un extremo físico y falta la terminación de ese extremo.
[Ficha del proveedor](https://www.nznelectronics.co.nz/products/max13487-ttl-rs485-autodirection-module)

## Conexiones según la ficha del módulo rev. 1.1

| Lado | Etiqueta | Función y conexión prevista |
| --- | --- | --- |
| UART | `VCC` | Fuente regulada de 5 V |
| UART | `GND` | Tierra común con la ESP32 |
| UART | `RXD` | Entrada del módulo. Recibe `TX` de la ESP32 a 3,3 V según NZN. |
| UART | `TXD` | Salida del módulo, cercana a 5 V en reposo. Adaptar a 3,3 V antes de conectarla a `RX` de la ESP32. |
| RS-485 | `D+/A`, `D−/B` | Par diferencial. Confirmar la polaridad con la ficha del equipo remoto. |
| RS-485 | `GND` | Referencia del bus según el cableado del equipo remoto. |

Con el módulo alimentado y la UART de la ESP32 desconectada, verificar en
banco el sentido y los niveles de las señales. Medir también la tensión que
llega a `RX` tras la adaptación. La ficha de NZN advierte que la salida UART
del módulo queda cerca de 5 V en reposo. Espressif especifica una tolerancia
de 3,6 V para los GPIO. [FAQ de hardware de Espressif](https://docs.espressif.com/projects/esp-faq/en/latest/hardware-related/hardware-design.html#what-is-the-voltage-tolerance-of-gpios-of-esp-chips)

## Integración y verificación pendientes

- Elegir una UART libre y declarar explícitamente `rxPin` y `txPin` al
  inicializarla. `GPIO16`/`GPIO17` son candidatos si el módulo ESP32 los deja
  libres. Arduino-ESP32 3.0 cambió los pines predeterminados de UART2 en el
  ESP32 clásico y puede usar `GPIO4`, previsto para el DS18B20.
  [Pinout de la placa](../inventory.md#pinout-de-la-placa-de-30-pines) · [API de UART](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/serial.html) · [Cambios de Arduino-ESP32 3.0](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/2.x_to_3.0.html#uart-hardwareserial)
- Para probar la comunicación, usar la configuración Modbus RTU y la
  solicitud de lectura documentadas para la CWT-Soil-THCPH-S.
  [Ficha de la sonda](../cwt-soil-thcph-s/README.md)
- Registrar en [Pruebas.md](../../Pruebas.md) los niveles medidos, la
  comunicación en ambos sentidos y el consumo del módulo en reposo y al
  transmitir. Para el presupuesto energético, medir el módulo completo
  con sus LED.
