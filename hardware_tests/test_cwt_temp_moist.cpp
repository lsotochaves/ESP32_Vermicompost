#include "MonitorWeb.h"
#include "SensorManager.h"
#include "SoilCWT.h"
#include "TemperatureDS18B20.h"
#include "SoilMoistureAnalog.h"

using namespace vermi;

static constexpr uint32_t POLL_MS = 2000;
static constexpr uint16_t CWT_ID = 1, TEMP_ID = 2, MOIST_ID = 3;
static constexpr int DRY_RAW = 3200, WET_RAW = 1200;  // Calibración provisional.
static SoilCWT cwt(CWT_ID, Serial2, 16, 17);  // RX2, TX2
static TemperatureDS18B20 temp(TEMP_ID, 4);
static SoilMoistureAnalog moist(MOIST_ID, 34, DRY_RAW, WET_RAW);
static SensorManager sensors;

// Si falta una sonda, las demás cambian de posición en el arreglo.
static void formatReadings(const Reading* readings, size_t count, int raw) {
    char humidity[24] = "sin lectura", temperature[24] = "sin lectura";
    char ec[24] = "sin lectura", ds[24] = "sin lectura", index[32] = "revisar señal";
    for (size_t i = 0; i < count; ++i) {
        const Reading& r = readings[i];
        if (r.sensorId == CWT_ID) {
            if (r.metricId == METRIC_SOIL_MOIST_PCT)
                snprintf(humidity, sizeof(humidity), "%.1f %%", r.value);
            if (r.metricId == METRIC_TEMPERATURE_C)
                snprintf(temperature, sizeof(temperature), "%.1f °C", r.value);
            if (r.metricId == METRIC_SOIL_EC_US_CM)
                snprintf(ec, sizeof(ec), "%.0f µS/cm", r.value);
        } else if (r.sensorId == TEMP_ID && r.metricId == METRIC_TEMPERATURE_C) {
            snprintf(ds, sizeof(ds), "%.2f °C", r.value);
        } else if (r.sensorId == MOIST_ID && r.metricId == METRIC_SOIL_MOIST_PCT) {
            snprintf(index, sizeof(index), "%.1f/100", r.value);
        }
    }
    snprintf(result, sizeof(result),
             "CWT · Humedad: %s | CWT · Temperatura: %s | CWT · Conductividad: %s"
             " | DS18B20 · Temperatura: %s | HW-101 · Índice de humedad provisional: %s (ADC %d)",
             humidity, temperature, ec, ds, index, raw);
}

void setup() {
    Serial.begin(115200);
    sensors.add(&cwt);
    sensors.add(&temp);
    sensors.add(&moist);
    sensors.beginAll();
    beginWeb();
    Serial.println("CWT RX16/TX17 | DS18B20 D4 | HW-101 D34");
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
    Reading readings[5];  // CWT (3), DS18B20 (1), HW-101 (1).
    const size_t count = sensors.sampleAll(readings, 5, start / 1000);
    formatReadings(readings, count, moist.lastRaw());
    Serial.println(result);
}
