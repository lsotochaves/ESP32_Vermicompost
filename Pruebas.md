# Pruebas de Hardware — Vermicompost Monitor

## CWT · Alineación de la respuesta Modbus

En 14 consultas por WiFi con el firmware anterior, RX2 registró 22 flancos
descendentes por consulta y el receptor se detuvo al recibir 11 bytes.
Las capturas comenzaban con `24`, `34` o `68`, seguidos por
`00 00 00 03 05 CB 01 03 06 00`. Los seis bytes anteriores a `01 03 06`
coinciden con el final de la solicitud. El origen de ese prefijo sigue
sin confirmar. La captura no contiene una respuesta completa ni su CRC.

En la [prueba de escritorio](tests/cwt_response.cpp), las capturas originales
se clasifican como incompletas. Al añadir los siete bytes sintéticos de una
respuesta válida, el receptor recupera la trama tras descartar el prefijo.
También se verificaron eco completo, cabeceras solapadas, CRC incorrecto,
excepciones y ausencia de respuesta. La prueba compila con C++11 sin Arduino.

**Verificación física pendiente tras el flash.** Consulte
[las lecturas](http://vermicompost.local/lecturas) con la sonda alimentada.
Compruebe el CRC y las tres medidas en varias consultas consecutivas.
Registre `RX total`, `Bytes descartados`, `Trama` y `RX hex` si falla.

## DS18B20 — Sensor de Temperatura

### Prueba de temperatura con la mano
- **Descripción:** Se sostuvo el sensor con la mano para transferirle calor por contacto directo.
- **Resultado:** La temperatura subió gradualmente durante el contacto. Al soltar el sensor, la temperatura bajó lentamente por convección con el aire.
- **Observación:** El sensor tiene inercia térmica notable — comportamiento esperado y favorable para medir la masa de un lecho de vermicompost (proceso lento).
- **Estado:** ✅ Exitosa

---

### Prueba de desconexión y reconexión
- **Descripción:** Se desconectó el pin DQ del sensor mientras el sistema estaba en operación.
- **Resultado:** El sistema reportó `ERROR: sensor desconectado` correctamente. Al reconectar el DQ, las lecturas se reanudaron sin necesidad de reiniciar el ESP32.
- **Estado:** ✅ Exitosa

---

## Deep Sleep + Temperatura

### Prueba de ciclo deep sleep con lectura y envío por UART
- **Archivo:** `hardware_tests/test_deepSlp_temp.cpp`
- **Descripción:** El ESP32 despierta por timer, lee el DS18B20 en el pin D4 (GPIO4), envía la temperatura por UART y entra en deep sleep por 10 segundos. Cada despertar re-ejecuta `setup()` desde cero.
- **Resultado:** El chip reportó `rst:0x5 (DEEPSLEEP_RESET)` confirmando el despertar desde deep sleep, seguido de una lectura correcta (`24.31 °C`) y la entrada al siguiente ciclo de sleep.
- **Observación:** Valida la base del sistema — despertar por tiempo, captura de datos y transmisión — sin corromper el ciclo entre reinicios.
- **Estado:** ✅ Exitosa
