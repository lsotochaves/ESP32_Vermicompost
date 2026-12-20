// Prueba de escritorio. Compilar con C++11 o posterior, sin Arduino.
#include "../lib/Sensors/CwtResponse.h"
#include <cassert>
#include <cstdio>
#include <vector>

using vermi::CwtResponse;
using Status = CwtResponse::Status;
using Bytes = std::vector<uint8_t>;

static CwtResponse receive(const Bytes& bytes, Status expected) {
    CwtResponse rx;
    bool complete = false;
    for (auto b : bytes) {
        assert(!complete);  // No cortar la respuesta antes del último byte.
        complete = rx.push(b);
    }
    if (!complete) rx.timeout();
    assert(rx.status == expected);
    assert(rx.received == bytes.size());
    return rx;
}

int main() {
    const Bytes echo = {1, 3, 0, 0, 0, 3, 5, 0xCB};
    const Bytes exception = {1, 0x83, 2, 0xC0, 0xF1};
    // Respuesta sintética de tres registros. CRC fijo independiente del receptor.
    const Bytes good = {1, 3, 6, 0, 0xA0, 0, 0xEF, 0, 0x75, 0x51, 0x7E};
    auto check = [&](Bytes prefix, size_t discarded, size_t echoes) {
        prefix.insert(prefix.end(), good.begin(), good.end());
        auto rx = receive(prefix, Status::Ok);
        assert(rx.discarded() == discarded && rx.echoes == echoes);
        assert(rx.length == good.size() && !std::memcmp(rx.frame, good.data(), rx.length));
    };

    check({}, 0, 0);
    check(echo, 0, 1);
    check({0xFF, 1, 3, 0, 0, 0, 3, 5, 0xCB}, 1, 1);
    for (uint8_t first : {0x24, 0x34, 0x68}) {
        Bytes prefix = {first, 0, 0, 0, 3, 5, 0xCB};
        check(prefix, 7, 0);
        // La captura real termina aquí. Por sí sola jamás debe producir medidas.
        prefix.insert(prefix.end(), good.begin(), good.begin() + 4);
        auto partial = receive(prefix, Status::Incomplete);
        assert(partial.length == 4 && partial.discarded() == 7);
    }
    check(Bytes(150, 0x55), 150, 0);
    check({1, 3, 6, 1, 3}, 5, 0);  // Cabecera falsa solapada.
    for (size_t n = 1; n < good.size(); ++n) {
        auto partial = receive(Bytes(good.begin(), good.begin() + n), Status::Incomplete);
        assert(partial.length == n);
    }
    // Alterar cada bit de datos y CRC por separado. Ningún fallo puede dar una medida.
    for (size_t i = 3; i < good.size(); ++i) {
        for (unsigned bit = 0; bit < 8; ++bit) {
            auto corrupt = good;
            corrupt[i] ^= 1u << bit;
            receive(corrupt, Status::BadCrc);
            check(corrupt, corrupt.size(), 0);
        }
    }
    auto damaged = good;
    damaged.back() ^= 1;
    receive(damaged, Status::BadCrc);
    check(damaged, damaged.size(), 0);
    receive({}, Status::Timeout);
    assert(receive(echo, Status::Timeout).echoes == 1);
    receive({2, 3, 6, 2, 0x92, 0xFF, 0x9B, 3, 0xE8, 0xCC, 0xFF}, Status::InvalidHeader);
    receive({1, 3, 4, 0, 0, 0, 0}, Status::InvalidHeader);
    receive({1, 0x83, 2, 0xC0, 0xF0}, Status::BadCrc);
    auto prefixed = echo;
    prefixed.insert(prefixed.end(), exception.begin(), exception.end());
    auto error = receive(prefixed, Status::Exception);
    assert(error.length == 5 && error.frame[2] == 2 && error.echoes == 1);
    std::puts("CWT OK");
}
