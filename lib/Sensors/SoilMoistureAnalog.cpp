#include "SoilMoistureAnalog.h"
#include <Arduino.h>

namespace vermi {

SoilMoistureAnalog::SoilMoistureAnalog(uint16_t id, int adcPin, int dryRaw, int wetRaw)
    : _id(id), _pin(adcPin), _dry(dryRaw), _wet(wetRaw) {}

bool SoilMoistureAnalog::begin() {
    pinMode(_pin, INPUT);
    analogReadResolution(12);   // 0..4095
    (void)analogRead(_pin);     // Arduino-ESP32 registra el canal en la primera lectura.
    analogSetPinAttenuation(_pin, ADC_11db);
    return true;
}

size_t SoilMoistureAnalog::sample(Reading* out, size_t maxOut, uint32_t now) {
    if (!out || maxOut < 1 || _dry == _wet) return 0;

    _raw = analogRead(_pin);
    // En los extremos del ADC no se puede estimar la humedad.
    if (_raw <= 0 || _raw >= 4095) return 0;
    // Map raw -> percent. dry = 0 %, wet = 100 %. Clamp to [0,100].
    float pct = 100.0f * (float)(_dry - _raw) / (float)(_dry - _wet);
    if (pct < 0)   pct = 0;
    if (pct > 100) pct = 100;

    out[0] = { _id, METRIC_SOIL_MOIST_PCT, pct, now };
    return 1;
}

} // namespace vermi
