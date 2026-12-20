#include "SoilCWT.h"
#include <Arduino.h>

namespace vermi {

constexpr uint32_t TIMEOUT_MS = 500;

static uint16_t readRegister(const uint8_t* data) {
    return (uint16_t(data[0]) << 8) | data[1];
}

bool SoilCWT::begin() {
    _port.begin(4800, SERIAL_8N1, _rxPin, _txPin);
    return static_cast<bool>(_port);
}

size_t SoilCWT::sample(Reading* out, size_t maxOut, uint32_t now) {
    _diag = Diagnostic{};
    if (!out || maxOut < 3 || !_port) return 0;

    // Descartar los bytes que quedaron de la consulta anterior.
    for (int pending = _port.available(); pending > 0; --pending) _port.read();
    _diag.written = _port.write(CWT_REQUEST, sizeof(CWT_REQUEST));
    if (_diag.written != sizeof(CWT_REQUEST)) {
        _diag.status = Status::WriteError;
        return 0;
    }

    const uint32_t start = millis();
    while (millis() - start < TIMEOUT_MS) {
        const int byteRead = _port.read();
        if (byteRead < 0) {
            delay(1);
            continue;
        }
        if (_diag.push(static_cast<uint8_t>(byteRead))) break;
    }

    if (_diag.status == Status::Exception) return 0;
    if (_diag.status != Status::Ok) {
        _diag.timeout();
        return 0;
    }

    const auto& frame = _diag.frame;
    const float humidity = readRegister(frame + 3) / 10.0f;
    const float temperature = static_cast<int16_t>(readRegister(frame + 5)) / 10.0f;
    const float conductivity = readRegister(frame + 7);
    out[0] = { _id, METRIC_SOIL_MOIST_PCT, humidity, now };
    out[1] = { _id, METRIC_TEMPERATURE_C, temperature, now };
    out[2] = { _id, METRIC_SOIL_EC_US_CM, conductivity, now };
    return 3;
}

} // namespace vermi
