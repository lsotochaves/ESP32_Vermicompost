#include "MonitorWeb.h"
#include "SoilCWT.h"
#include "SensorManager.h"
#include <driver/gpio.h>

using namespace vermi;

// MAX13487: TXD adaptado a 3,3 V -> RX2. TX2 -> RXD del módulo.
static constexpr gpio_num_t RX_PIN = GPIO_NUM_16;
static constexpr int TX_PIN = 17;
static constexpr uint32_t POLL_MS = 1000;
static SoilCWT cwt(1, Serial2, RX_PIN, TX_PIN);
static SensorManager sensors;
static volatile uint32_t fallingEdges = 0;
static bool counting = false;

static void IRAM_ATTR onRxFall(void*) {
    fallingEdges = fallingEdges + 1;
}

static bool beginRxCounter() {
    // Conservar la entrada de UART2. pinMode() cambiaría el dueño del pin.
    const esp_err_t err = gpio_install_isr_service(0);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) return false;
    return gpio_set_intr_type(RX_PIN, GPIO_INTR_NEGEDGE) == ESP_OK &&
           gpio_isr_handler_add(RX_PIN, onRxFall, nullptr) == ESP_OK;
}

static const char* statusText(const SoilCWT::Diagnostic& d, uint32_t edges) {
    using Status = SoilCWT::Status;
    switch (d.status) {
        case Status::NotReady: return "UART2 no disponible";
        case Status::WriteError: return "Escritura UART incompleta";
        case Status::Timeout:
            if (d.echoes) return "Solo eco, sin respuesta";
            if (!counting) return "Tiempo agotado, sin bytes";
            return edges ? "Tiempo agotado, flancos sin bytes" : "Tiempo agotado, sin flancos ni bytes";
        case Status::Incomplete: return "Trama incompleta";
        case Status::InvalidHeader: return "Dirección, función o longitud inesperada";
        case Status::BadCrc: return "CRC incorrecto";
        case Status::Exception: return "Excepción Modbus (código en el tercer byte)";
        case Status::Ok: return "Respuesta válida, CRC correcto";
    }
    return "Sin diagnóstico";
}

void setup() {
    Serial.begin(115200);
    sensors.add(&cwt);
    sensors.beginAll();
    counting = Serial2 && beginRxCounter();
    beginWeb();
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
    // Un solo escritor en la ISR. La diferencia también funciona al desbordar el contador.
    const uint32_t before = fallingEdges;
    const size_t count = sensors.sampleAll(readings, 3, start / 1000);
    const uint32_t edges = fallingEdges - before;
    const int level = gpio_get_level(RX_PIN);
    const uint32_t elapsed = millis() - start;
    const auto& d = cwt.diagnostic();

    char edgeText[20] = "no disponible";
    if (counting) snprintf(edgeText, sizeof(edgeText), "%lu", (unsigned long)edges);
    char hex[3 * sizeof(d.frame) + 1] = "-";
    for (size_t i = 0; i < d.length; ++i) {
        snprintf(hex + 3 * i, 4, "%02X%s", unsigned(d.frame[i]), i + 1 < d.length ? " " : "");
    }
    char values[112] = "";
    if (count == 3) {
        snprintf(values, sizeof(values),
                 " | Humedad: %.1f %% | Temperatura: %.1f °C | Conductividad: %.0f µS/cm",
                 readings[0].value, readings[1].value, readings[2].value);
    }
    static unsigned long sequence = 0;
    snprintf(result, sizeof(result),
             "CWT · Consulta %lu · 4800 8N1 | Estado: %s | TX2 · Solicitud: %u/8 bytes"
             " | RX2 · Flancos descendentes: %s | RX2 · Nivel al final: %s"
             " | RX total: %u bytes · %lu ms | Ecos completos: %u | Bytes descartados: %u"
             " | Trama: %u bytes | RX hex: %s%s",
             ++sequence, statusText(d, edges), unsigned(d.written), edgeText,
             level ? "HIGH" : "LOW", unsigned(d.received), (unsigned long)elapsed,
             unsigned(d.echoes), unsigned(d.discarded()), unsigned(d.length), hex, values);
    Serial.println(result);
}
