# ComWinTop CWT-Soil-THCPH-S — Sonda de sustrato RS-485

El modelo disponible es el `CWT-Soil-THCPH-S` de ComWinTop (CWT CO., LIMITED).
Mide temperatura, humedad, conductividad eléctrica y pH del lecho.
[Manual del fabricante V1.4, pp. 1–5, consultado el 9 de diciembre de 2026](https://www.electronicaembajadores.com/datos/pdf1/ss/sshu/sshu012.pdf)

## Variables y registros de lectura

El código de función es `0x03`. Usar los desplazamientos de la columna
«Dirección en la trama» al construir la solicitud. Cada registro ocupa dos
bytes, con el byte más significativo primero. Los rangos y exactitudes son
los que declara el manual para la sonda.
[Manual V1.4, pp. 1 y 3–4](https://www.electronicaembajadores.com/datos/pdf1/ss/sshu/sshu012.pdf) · [Especificación Modbus, §6.3](https://www.modbus.org/docs/Modbus_Application_Protocol_V1_1b3.pdf#page=15)

| Variable | Dirección en la trama | Referencia del manual | Conversión | Rango y exactitud declarados |
| --- | --- | --- | --- | --- |
| Humedad del sustrato | `0x0000` | `40001` | Entero sin signo ÷ 10 | 0–100 en la escala del manual, rotulada `%RH`. Exactitud declarada de 3 % en 0–50 y 5 % en 50–100. |
| Temperatura del sustrato | `0x0001` | `40002` | Entero de 16 bits con signo ÷ 10, en °C | −40 a 80 °C. ±0,5 °C a 25 °C. |
| Conductividad eléctrica | `0x0002` | `40003` | Entero sin signo, en µS/cm | 0–20 000 µS/cm. ±3 % en 0–10 000 y ±5 % en 10 000–20 000. |
| pH del sustrato | `0x0003` | `40004` | Entero sin signo ÷ 10 | 3–9. ±0,3 unidades de pH. |

Mantener la humedad del sustrato separada de la humedad relativa ambiental.
La base de la escala de humedad de la sonda queda por confirmar. El mapa
también lista salinidad (`0x0007`) y TDS (`0x0008`). Sus unidades y su
interpretación quedan por verificar antes de incorporarlos al contrato de datos.

## Alimentación y conexión

La ficha indica 4,5–30 V CC en las especificaciones y 5–30 V CC en la tabla
de cableado. Usar **5–30 V CC**, el intervalo común a ambas secciones.
La potencia máxima declarada es 0,5 W a 24 V CC.
[Manual V1.4, pp. 1–2](https://www.electronicaembajadores.com/datos/pdf1/ss/sshu/sshu012.pdf)

| Color en el manual | Señal | Conexión prevista |
| --- | --- | --- |
| Marrón | `+` | Positivo de la fuente CC de la sonda |
| Negro | `−` | Retorno de la fuente y referencia común con el adaptador no aislado |
| Amarillo | `A+` | `D+/A` del adaptador RS-485 |
| Azul | `B−` | `D−/B` del adaptador RS-485 |

Para conectar la sonda a la UART de la ESP32, usar el adaptador MAX13487.
Alimentar el adaptador con 5 V regulados y adaptar su salida `TXD` a 3,3 V
antes de conectarla a `RX` de la ESP32. La fuente de 9 V puede alimentar la
sonda si entrega CC regulada con la polaridad y corriente necesarias.
[Adaptador MAX13487](../max13487/README.md) · [Entrada de alimentación](../power-input.md)

## Primera lectura Modbus RTU

- Para la primera prueba, usar los valores de fábrica del manual. Dirección
  `1`, `4800` bit/s, 8 bits de datos, sin paridad y 1 bit de parada (`8N1`).
- Solicitud de solo lectura de los cuatro registros. `01 03 00 00 00 04 44 09`.
  El texto del manual imprime `0x30` para lectura. La trama del propio manual
  y la especificación de Modbus usan `0x03`.
- Trama sintética para probar el decodificador. `01 03 08 02 92 FF 9B 03 E8 00 38 57 B6`.
  Contiene los datos del ejemplo del manual con el CRC corregido. Debe devolver
  humedad 65,8 en la escala de la sonda, temperatura −10,1 °C,
  conductividad 1000 µS/cm y pH 5,6. El pH sale de `0x0038`.
- Validar dirección, función, cantidad de bytes y CRC antes de decodificar.
  Probar que se rechaza la respuesta impresa en el manual, que termina en
  `38 75` en lugar de `57 B6`. Probar también un tiempo de espera agotado.

[Manual V1.4, pp. 3–4](https://www.electronicaembajadores.com/datos/pdf1/ss/sshu/sshu012.pdf) · [Especificación Modbus, §6.3](https://www.modbus.org/docs/Modbus_Application_Protocol_V1_1b3.pdf#page=15)

## Verificación en banco y calibración

Registrar en [Pruebas.md](../../Pruebas.md) la tensión de
alimentación, la configuración efectiva del bus y una captura real de la
solicitud y la respuesta. Medir el consumo y el tiempo desde el encendido
hasta una lectura estable si se contempla apagar la sonda entre ciclos.

Antes de interpretar las lecturas en vermicompost, comparar temperatura,
humedad, conductividad y pH con referencias adecuadas. Registrar material,
profundidad de inserción, compactación, temperatura y método de referencia.
Confirmar la base de la escala de humedad y evaluar el sesgo antes de aplicar
una corrección. Las cifras de la ficha describen la sonda en las condiciones
de su especificación. La exactitud en el lecho queda pendiente de verificar.
