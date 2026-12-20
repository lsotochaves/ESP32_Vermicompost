#pragma once
#include "core/ISensor.h"
#include "CwtResponse.h"
#include <HardwareSerial.h>

namespace vermi {

class SoilCWT : public ISensor {
public:
    using Status = CwtResponse::Status;
    struct Diagnostic : CwtResponse {
        size_t written = 0;
    };
    const Diagnostic& diagnostic() const { return _diag; }

    SoilCWT(uint16_t id, HardwareSerial& port, int rxPin, int txPin)
        : _id(id), _port(port), _rxPin(rxPin), _txPin(txPin) {}

    bool begin() override;
    // Devuelve humedad, temperatura y conductividad de una misma consulta.
    size_t sample(Reading* out, size_t maxOut, uint32_t now) override;
    const char* name() const override { return "SoilCWT"; }
    uint16_t id() const override { return _id; }

private:
    uint16_t _id;
    HardwareSerial& _port;
    int _rxPin;
    int _txPin;
    Diagnostic _diag;
};

} // namespace vermi
