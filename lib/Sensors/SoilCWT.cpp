#include "SoilCWT.h"
#include <Arduino.h>
#include <cstring>

namespace vermi {

constexpr uint32_t TIMEOUT_MS = 500;

// Modbus RTU: sonda 1, función 03, registros 0 a 2, CRC en orden bajo-alto.
constexpr uint8_t REQUEST[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x03, 0x05, 0xCB};
constexpr size_t RESPONSE_SIZE = 11;  // Cabecera, 3 registros y CRC.

static uint16_t modbusCrc(const uint8_t* data, size_t length) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < length; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit) {
            bool carry = crc & 1;
            crc >>= 1;
            if (carry) crc ^= 0xA001;
        }
    }
    return crc;
}

static uint16_t readRegister(const uint8_t* data) {
    return (uint16_t(data[0]) << 8) | data[1];
}

bool SoilCWT::begin() {
    _port.begin(4800, SERIAL_8N1, _rxPin, _txPin);
    return static_cast<bool>(_port);
}

size_t SoilCWT::sample(Reading* out, size_t maxOut, uint32_t now) {
    if (!out || maxOut < 3) return 0;

    // Descartar los bytes que quedaron de la consulta anterior.
    for (int pending = _port.available(); pending > 0; --pending) _port.read();
    if (_port.write(REQUEST, sizeof(REQUEST)) != sizeof(REQUEST)) return 0;

    const uint32_t start = millis();
    uint8_t frame[RESPONSE_SIZE];
    size_t length = 0;
    while (millis() - start < TIMEOUT_MS) {
        const int byteRead = _port.read();
        if (byteRead < 0) {
            delay(1);
            continue;
        }
        frame[length++] = static_cast<uint8_t>(byteRead);
        // Algunos adaptadores devuelven una copia de la solicitud antes de la respuesta.
        if (length == sizeof(REQUEST) && std::memcmp(frame, REQUEST, length) == 0) {
            length = 0;
            continue;
        }
        if (length == RESPONSE_SIZE || (length == 5 && frame[1] == 0x83)) break;
    }

    if (length != RESPONSE_SIZE || frame[0] != REQUEST[0] ||
        frame[1] != REQUEST[1] || frame[2] != 6 || modbusCrc(frame, length) != 0) {
        return 0;
    }

    const float humidity = readRegister(frame + 3) / 10.0f;
    const float temperature = static_cast<int16_t>(readRegister(frame + 5)) / 10.0f;
    const float conductivity = readRegister(frame + 7);
    out[0] = { _id, METRIC_SOIL_MOIST_PCT, humidity, now };
    out[1] = { _id, METRIC_TEMPERATURE_C, temperature, now };
    out[2] = { _id, METRIC_SOIL_EC_US_CM, conductivity, now };
    return 3;
}

} // namespace vermi
