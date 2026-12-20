# Guía de conexiones

Este montaje conecta la ESP32 DevKit V1 de 30 pines a tres sondas del lecho.
El [diagnóstico activo](../hardware_tests/test_cwt.cpp) solo consulta la CWT.
El diagrama conserva las conexiones de las tres sondas para la prueba conjunta.

**Desenchufe el adaptador de la pared y retire el USB antes de mover cables.**
A la protoboard solo llega corriente continua de baja tensión. Los 120 V de
la toma de pared se conectan únicamente al adaptador.

## Diagrama del montaje completo

```text
Jack +9 V ──┬──────────────────────────── CWT · café (+)
            ├── RECOM 5 V ─────┬──────── ESP32 · VIN (sin USB)
            │                  └──────── MAX13487 · VCC
            └── RECOM 3,3 V ───┬──────── HW-101 · VCC
                               ├──────── DS18B20 · VDD
                               └──[4,7 kΩ]──┐
ESP32 · D4  (GPIO4) ────────────────────────●── DS18B20 · DQ
ESP32 · D34 (GPIO34) ────────────────────────── HW-101 · AOUT

CWT · amarillo (A+) ───────────────────── MAX13487 · D+/A
CWT · azul     (B−) ───────────────────── MAX13487 · D−/B
ESP32 · TX2 (GPIO17) ──────────────────── MAX13487 · RXD
ESP32 · RX2 (GPIO16) ──●────[10 kΩ]────── MAX13487 · TXD
                       └────[20 kΩ]────── GND

GND común · jack, ambos RECOM, ESP32, MAX13487 (ambos GND),
            CWT (negro), DS18B20 y HW-101.
```

## 1. Del adaptador al jack de 9 V

El adaptador entrega 9 V de corriente continua y tiene el positivo en el
centro de la clavija. En el prototipo se midieron **9,5 V**. La clavija
entra en el jack hembra Tensility `54-00166`.

Identifique la boca del jack por donde entra la clavija. En el jack que se
probó, las tres patillas se conectan así.

| Patilla del jack | Conexión en la protoboard |
| --- | --- |
| La más alejada de la boca | Línea de +9 V |
| La del medio | Línea de GND común |
| La lateral | Se deja libre. Es el contacto conmutado. |

El pin que se ve **dentro de la boca** lleva el positivo hasta la patilla
trasera. La patilla del medio **por fuera** es GND. Si usa otro jack,
compruebe la distribución antes de conectarlo.

Fije los cables para que no se suelten ni se toquen. Con el jack solo,
enchufe el adaptador y ponga el multímetro en voltaje de corriente continua.
Coloque la punta negra en GND y la roja en la patilla trasera. Debe leer
cerca de **+9 V**. Si la lectura es negativa, revise la polaridad antes de
continuar. Desenchufe el adaptador.

## 2. Del jack a los dos reguladores

Reserve líneas separadas para **9 V**, **5 V**, **3,3 V** y **GND**.
Si la protoboard tiene los rieles cortados a la mitad, una con un puente
los dos tramos que deban llevar la misma tensión.

Coloque cada regulador con sus tres patillas en filas independientes.
Identifique la patilla 1 con el [dibujo de RECOM, página 7](https://recom-power.com/pdf/Innoline/R-78K-1.0.pdf#page=7).
En ambos modelos la patilla central es GND.

| Regulador | Patilla 1 · entrada | Patilla 2 · GND | Patilla 3 · salida |
| --- | --- | --- | --- |
| `R-78K5.0-1.0` | +9 V del jack | GND común | Línea de +5 V |
| `R-78K3.3-1.0` | +9 V del jack | GND común | Línea de +3,3 V |

Lleve un cable de la línea de 9 V a la patilla 1 de cada regulador.
Así los dos reciben directamente la tensión del jack. Mantenga separadas
las salidas de 5 V y 3,3 V.

Antes de conectar los equipos, enchufe el adaptador y mida cada salida.
Deje la punta negra en GND y toque con la roja la patilla 3 de cada
regulador. Compruebe que obtiene 5 V y 3,3 V respectivamente. Desenchufe
el adaptador para seguir con el cableado.

## 3. Alimentación de la ESP32 y del traductor

Conecte la línea de **5 V** al pin `VIN` de la ESP32 y al pin `VCC` del
traductor. Conecte un pin `GND` de la ESP32 y el `GND` que está junto a los
pines de datos del traductor a la misma línea de GND del jack.

El RECOM de **3,3 V** alimenta el DS18B20, su resistencia y el HW-101.
Deje libre el pin `3V3` de la ESP32 para mantener separadas las salidas
de los reguladores. Desconecte los 5 V de `VIN` antes de usar el USB.

## 4. De la sonda CWT a la alimentación y a la bornera azul

El cable café y el negro alimentan la sonda. El amarillo y el azul llevan
los datos al traductor.

| Cable de la sonda | Dónde se conecta |
| --- | --- |
| Café (marrón) | +9 V del jack, antes de los reguladores |
| Negro | GND común de la protoboard |
| Amarillo | Tornillo `D+/A` del traductor |
| Azul | Tornillo `D-/B` del traductor |

Conecte el tornillo `GND` de la bornera azul al mismo GND común. Los dos
GND del traductor comparten la misma referencia.

Para sujetar cada cable, afloje el tornillo correspondiente e introduzca
la punta pelada en la abertura frontal de la bornera. Apriete el tornillo
y tire suavemente del cable para comprobar que quedó sujeto. Evite dejar
hilos de cobre sueltos entre terminales.

## 5. Del traductor a la ESP32

Con la placa de frente y el conector USB hacia abajo, busque `RX2` y `TX2`
en la fila derecha. El [monitor](../hardware_tests/test_cwt_temp_moist.cpp)
usa `GPIO16` para recibir y `GPIO17` para transmitir.

- Conecte `TX2` (GPIO17) de la ESP32 directamente a `RXD` del traductor.
- Para conectar `TXD` del traductor a `RX2` (GPIO16), arme el divisor de
  tensión que se muestra abajo. La salida del traductor puede llegar a 5 V.

```text
TXD del traductor ──[ 10 kΩ ]──●──[ 20 kΩ ]── GND común
                               │
                         RX2 de la ESP32
                            (GPIO16)
```

Conecte un extremo de la resistencia de 10 kΩ a `TXD` y el otro a una fila
libre de la protoboard. En esa misma fila coloque un extremo de la
resistencia de 20 kΩ. Lleve el extremo restante a GND.

**Antes de conectar RX2**, encienda el montaje y mida entre la unión de
las resistencias (punta roja) y GND (punta negra). Con `TXD` en reposo a
5 V, debe obtener unos **3,3 V**. Si mide 5 V en la unión, revise el divisor.
Apague el montaje y conecte `RX2` a esa fila una vez comprobada la tensión.

## 6. Temperatura y humedad adicionales

Confirme el marcado de cada cable en su unidad. Con el USB hacia abajo,
`D4` es el quinto pin desde abajo a la derecha y `D34` el cuarto desde
arriba a la izquierda.

| Sonda | Alimentación | Retorno | Señal |
| --- | --- | --- | --- |
| [DS18B20](ds18b20/README.md) | VDD a 3,3 V | GND común | DQ a D4. Coloque 4,7 kΩ entre esa misma fila y 3,3 V. |
| [HW-101](hw-101/README.md) | VCC a 3,3 V | GND común | AOUT a D34 (ADC1). |

Antes de unir AOUT a D34, mida entre AOUT y GND. La ficha del HW-101
indica de 0 a 3,0 V. Si excede ese rango, revise el módulo y la alimentación.
Apague el montaje antes de conectar la señal. Mantenga secos la electrónica
y el conector de la sonda.

## 7. Carga y comprobación por WiFi

1. Con el adaptador desenchufado, desconecte `VIN` y aísle las señales
   de los módulos externos sin alimentación. Conecte la ESP32 por USB.
2. En PlatformIO use **Upload** con la configuración actual (`esp32dev`,
   `COM4`). Si Windows le asigna otro puerto, seleccione el de la ESP32.
   El programa usa las credenciales de `include/secrets.h`.
3. Retire el USB, restablezca las señales y los 5 V en `VIN` y enchufe el
   adaptador. El USB por sí solo deja sin alimentación los dos RECOM.
4. Desde la misma red abra [el monitor](http://vermicompost.local/) o
   [las lecturas en texto](http://vermicompost.local/lecturas). Si el nombre
   no resuelve, use la IP de la ESP32 asignada por el router. La salida
   serie a 115200 baudios también imprime la IP al conectar.

### Diagnóstico de la CWT

Con `TEST_CWT` activo, el monitor consulta la dirección 1 a 4800 8N1 cada
segundo. Cuenta los flancos de alto a bajo en RX2 desde el inicio de la
consulta hasta que llega la trama o se agota la espera de 500 ms.
`HIGH` o `LOW` describe solo el nivel al final. El contador incluye el eco.
`8/8` indica los bytes que la UART reporta escritos, sin confirmar su llegada a la sonda.

`RX total` cuenta los bytes leídos durante la consulta. El receptor separa los
ecos completos de la solicitud y busca la respuesta de tres registros
(`01 03 06`, 11 bytes) o una excepción (`01 83`, 5 bytes). Solo acepta
tramas con CRC válido. `Bytes descartados` excluye los ecos completos y la
trama que se muestra en `RX hex`.

Por ejemplo, si llegaron 7 bytes ajenos seguidos de una respuesta válida,
el monitor indicará `RX total: 18 bytes`, `Bytes descartados: 7` y
`Trama: 11 bytes`. Si aparecen solo `01 03 06 00` y se agota la espera,
la cabecera llegó pero faltan siete bytes. No se muestran medidas en ese caso.

| Resultado | Qué revisar |
| --- | --- |
| Sin flancos ni bytes | Alimentación, GND común, TX2 hacia RXD y retorno desde TXD por el divisor. |
| Flancos sin bytes o trama incompleta | Niveles de señal, conexiones y velocidad. |
| Solo eco | Regresó la solicitud. Verifique la alimentación de la sonda, A/B y la dirección. |
| CRC incorrecto | La trama llegó dañada. Revise las conexiones del bus y la referencia de tierra. |
| Excepción Modbus | El tercer byte de la respuesta indica el código de error. |
| Respuesta válida | Se muestran humedad, temperatura y conductividad de la CWT. |

### Prueba conjunta opcional

Para volver a ella, en [main.cpp](../src/main.cpp) comente `#define TEST_CWT`,
active `#define TEST_CWT_TEMP_MOIST` y vuelva a cargar el programa.
Cada dos segundos se consultan humedad, temperatura y conductividad de
la CWT, temperatura del DS18B20 e índice de humedad del HW-101. La página
muestra también el ADC de 12 bits. Los extremos 0 y 4095 indican que se
debe revisar la señal. Una entrada desconectada puede dar valores fluctuantes.
Las referencias 3200 (seco) y 1200 (húmedo) son provisionales. Siga la
[guía de calibración](hw-101/README-calibracion.md) antes de interpretar el índice.

## Referencias

- [Plano del jack Tensility 54-00166](https://tensility.s3.us-west-2.amazonaws.com/uploads/pdffiles/54-00166.pdf) y [mediciones del prototipo](power-input.md).
- [Distribución de pines de la ESP32 DevKit V1](inventory.md#pinout-de-la-placa-de-30-pines).
- [Cableado de la sonda ComWinTop, página 2](https://www.electronicaembajadores.com/datos/pdf1/ss/sshu/sshu012.pdf#page=2).
- [Conexión y niveles de señal del traductor MAX13487](https://www.nznelectronics.co.nz/products/max13487-ttl-rs485-autodirection-module).
