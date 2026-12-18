#include "TemperatureDS18B20.h"

namespace vermi {

bool TemperatureDS18B20::begin() {
    _tempSensor.begin();
    _tempSensor.setResolution(BIT_RESOLUTION);
    return _tempSensor.getDeviceCount() > 0;
}

size_t TemperatureDS18B20::sample(Reading* out, size_t maxOut, uint32_t now) {
    if (!out || maxOut < 1) return 0;
    // Repetir la búsqueda si la sonda estaba desconectada al arrancar.
    if (_tempSensor.getDeviceCount() == 0 && !begin()) return 0;

    _tempSensor.requestTemperatures();
    float celsius = _tempSensor.getTempCByIndex(0);

    if (!(celsius >= -55.0f && celsius <= 125.0f)) return 0;

    out[0] = { _id, METRIC_TEMPERATURE_C, celsius, now };
    return 1;
}

} // namespace vermi
