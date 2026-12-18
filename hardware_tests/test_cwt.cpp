#include "MonitorWeb.h"
#include "SoilCWT.h"
#include "SensorManager.h"

using namespace vermi;

// MAX13487: TXD adaptado a 3,3 V -> RX2. TX2 -> RXD del módulo.
static constexpr int RX_PIN = 16;
static constexpr int TX_PIN = 17;
static constexpr uint32_t POLL_MS = 1000;
static SoilCWT cwt(1, Serial2, RX_PIN, TX_PIN);
static SensorManager sensors;
void setup() {
    Serial.begin(115200);
    sensors.add(&cwt);
    sensors.beginAll();
    beginWeb();
    delay(1000);
    Serial.println("CWT-Soil-THCPH-S | Modbus RTU 1 | 4800 8N1 | RX 16 TX 17");
}

void loop() {
    handleWiFi();
    static uint32_t previous = 0;
    const uint32_t start = millis();
    if (start - previous < POLL_MS) {
        delay(2);
        return;
    }
    previous = start;
    Reading readings[3];
    if (sensors.sampleAll(readings, 3, start / 1000) == 3) {
        snprintf(result, sizeof(result),
                 "Humedad: %.1f %% | Temperatura: %.1f °C | Conductividad: %.0f µS/cm",
                 readings[0].value, readings[1].value, readings[2].value);
    } else {
        snprintf(result, sizeof(result),
                 "CWT: sin respuesta válida. Revisar A/B, RX/TX, dirección y velocidad.");
    }
    Serial.println(result);
}
