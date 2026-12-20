#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace vermi {

// Modbus RTU: sonda 1, función 03, registros 0 a 2, CRC bajo-alto.
constexpr uint8_t CWT_REQUEST[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x03, 0x05, 0xCB};

// Una instancia por consulta. La ventana conserva posibles cabeceras solapadas
// si hay ruido, un eco incompleto o una primera trama con CRC incorrecto.
struct CwtResponse {
    enum class Status { NotReady, WriteError, Timeout, Incomplete, InvalidHeader,
                        BadCrc, Exception, Ok };
    Status status = Status::NotReady;
    size_t received = 0;
    size_t echoes = 0;
    size_t length = 0;
    uint8_t frame[11] = {};

    bool push(uint8_t byte) {
        ++received;
        if (used == sizeof(window)) {
            std::memmove(window, window + 1, sizeof(window) - 1);
            --used;
        }
        window[used++] = byte;

        if (used >= sizeof(CWT_REQUEST) &&
            std::memcmp(window + used - sizeof(CWT_REQUEST), CWT_REQUEST, sizeof(CWT_REQUEST)) == 0) {
            ++echoes;
            used = 0;
            return false;
        }
        if (used == sizeof(window) && window[0] == 1 && window[1] == 3 && window[2] == 6) {
            return validate(window, sizeof(window), Status::Ok);
        }
        if (used >= 5 && window[used - 5] == 1 && window[used - 4] == 0x83) {
            return validate(window + used - 5, 5, Status::Exception);
        }
        return false;
    }

    void timeout() {
        // Conservar una trama completa fallida para el diagnóstico de CRC.
        if (status == Status::BadCrc) return;
        if (received == echoes * sizeof(CWT_REQUEST)) {
            status = Status::Timeout;
            return;
        }
        for (size_t i = 0; i < used; ++i) {
            const size_t n = used - i;
            if (window[i] != 1) continue;
            if (n == 1 || (window[i + 1] == 0x83 && n < 5) ||
                (window[i + 1] == 3 && (n == 2 || window[i + 2] == 6))) {
                save(window + i, n, Status::Incomplete);
                return;
            }
        }
        save(window, used, Status::InvalidHeader);
    }

    size_t discarded() const { return received - echoes * sizeof(CWT_REQUEST) - length; }

private:
    uint8_t window[sizeof(frame)] = {};
    size_t used = 0;

    void save(const uint8_t* data, size_t n, Status result) {
        std::memcpy(frame, data, n);
        length = n;
        status = result;
    }

    bool validate(const uint8_t* data, size_t n, Status result) {
        uint16_t crc = 0xFFFF;
        for (size_t i = 0; i < n; ++i) {
            crc ^= data[i];
            for (int bit = 0; bit < 8; ++bit) {
                crc = (crc >> 1) ^ ((crc & 1) ? 0xA001 : 0);
            }
        }
        save(data, n, crc == 0 ? result : Status::BadCrc);
        return crc == 0;
    }
};

} // namespace vermi
