// Comentar ambas pruebas para volver al ciclo con deep sleep.
#define TEST_CWT_TEMP_MOIST
// #define TEST_CWT

#if defined(TEST_CWT_TEMP_MOIST) || defined(TEST_CWT)
// PlatformIO busca las dependencias de la prueba desde src.
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#ifdef TEST_CWT_TEMP_MOIST
#include <OneWire.h>
#include <DallasTemperature.h>
#include "../hardware_tests/test_cwt_temp_moist.cpp"
#else
#include "../hardware_tests/test_cwt.cpp"
#endif
#else
#include <Arduino.h>
#include "core/Reading.h"
#include "Scheduler.h"
#include "PowerManager.h"
#include "SensorManager.h"
#include "RtcDataStore.h"
#include "SoilMoistureAnalog.h"
// #include "TemperatureDS18B20.h"
#include "WiFiMqttTransport.h"

using namespace vermi;

// ----------------------- Configuration (edit here) -----------------------
static const ScheduleConfig SCHED = {
    /* sampleIntervalSec */ 900,    // measure every 15 min
    /* sendIntervalSec   */ 21600,  // upload every 6 h (24 samples per upload)
};

// With deep sleep there is no persistent loop: each wake re-runs setup() from
// scratch. The whole cycle therefore lives here, ending in deepSleepFor(),
// which never returns. Persistent state (buffer and timing) lives in RTC
// memory inside Scheduler and RtcDataStore.
void setup() {
    Serial.begin(115200);
    delay(50);

    // 1) Decide what to do during this wake cycle.
    Scheduler scheduler(SCHED);
    WakeAction action = scheduler.onWake();
    uint32_t now = scheduler.nowSec();

    // 2) Build the sensor set. Adding a sensor only requires another add().
    SensorManager sensors;
    static SoilMoistureAnalog soil(METRIC_SOIL_MOIST_PCT,
                                   /* ADC1 pin */ 34,
                                   /* dryRaw */ 3200,
                                   /* wetRaw */ 1200);
    sensors.add(&soil);
    // static TemperatureDS18B20 temp(METRIC_TEMPERATURE_C,
    //                                /* 1-Wire pin */ 4);
    // sensors.add(&temp);
    sensors.beginAll();

    // 3) Sample into a temporary buffer, then persist readings in RTC memory.
    Reading scratch[16];
    size_t got = sensors.sampleAll(scratch, 16, now);

    RtcDataStore store;
    for (size_t i = 0; i < got; ++i) {
        store.append(scratch[i]);
    }

    // 4) Power the radio only during a transmission cycle.
    if (action == WakeAction::SampleAndSend && store.count() > 0) {
        WiFiMqttTransport transport;
        if (transport.connect() && transport.send(store.data(), store.count())) {
            store.clear();
        }
        transport.disconnect();
    }

    // 5) Sleep until the next event. This call does not return.
    uint32_t sleepSec = scheduler.secondsUntilNextWake();
    Serial.printf("[vermi] now=%us action=%d buffered=%u -> sleep %us\n",
                  now,
                  static_cast<int>(action),
                  static_cast<unsigned>(store.count()),
                  sleepSec);
    Serial.flush();
    PowerManager::deepSleepFor(sleepSec);
}

void loop() {
    // Deep sleep restarts the ESP32 in setup(), so loop() is never reached.
}
#endif
