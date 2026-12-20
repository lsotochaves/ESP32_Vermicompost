#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#if __has_include("secrets.h")
#include "secrets.h"
#else
// Sin credenciales locales se puede ejecutar la prueba por USB.
static constexpr char WIFI_SSID[] = "";
static constexpr char WIFI_PASS[] = "";
#endif

static WebServer server(80);
static bool serving = false;
static uint32_t lastAttempt = 0;
static unsigned long httpRequests = 0;
static char result[512] = "Esperando la primera lectura…";

static const char PAGE[] PROGMEM = R"html(<!doctype html>
<html lang="es"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Vermicompost · Sensores del lecho</title>
<style>
body{margin:1rem;font:18px/1.6 system-ui,sans-serif}
pre{white-space:pre-wrap;overflow-wrap:anywhere;font:inherit;margin:0}
details{margin-top:1rem;font-size:15px}
summary{cursor:pointer}
</style>
</head><body>
<pre id="values">Esperando la primera lectura…</pre>
<details id="diagnostic" hidden>
<summary>Diagnóstico</summary>
<pre id="data"></pre>
</details>
<script>
const values = document.getElementById('values');
const diagnostic = document.getElementById('diagnostic');
const data = document.getElementById('data');
function render(text) {
  const lines = text.trim().split(' | ');
  diagnostic.hidden = !lines[0].startsWith('CWT · Consulta ');
  if (diagnostic.hidden) {
    values.textContent = lines.join('\n');
    data.textContent = '';
    return;
  }
  const names = ['Humedad', 'Temperatura', 'Conductividad'];
  const valid = lines.includes('Estado: Respuesta válida, CRC correcto');
  values.textContent = names.map(name => {
    const line = valid && lines.find(s => s.startsWith(name + ': '));
    return line ? line.replace('.', ',') : name + ': —';
  }).join('\n');
  data.textContent = lines.filter(s => !names.some(name => s.startsWith(name + ': '))).join('\n');
}
async function update() {
  const controller = new AbortController();
  const timeout = setTimeout(() => controller.abort(), 8000);
  try {
    const response = await fetch('/lecturas', {cache:'no-store', signal:controller.signal});
    if (!response.ok) throw Error();
    render(await response.text());
  } catch {
    render('Sin conexión con el ESP32. Reintentando…');
  } finally {
    clearTimeout(timeout);
    setTimeout(update, 1000);
  }
}
update();
</script></body></html>)html";

static void handleWiFi() {
    if (!WIFI_SSID[0]) return;
    static uint32_t lastReport = 0;
    if (!WiFi.isConnected()) {
        if (serving) {
            server.stop();
            MDNS.end();
            serving = false;
            Serial.println("WiFi desconectado.");
        }
        if (millis() - lastAttempt >= 20000) {
            lastAttempt = millis();
            Serial.println("Reintentando conexión WiFi...");
            WiFi.reconnect();
        }
        return;
    }
    if (!serving) {
        server.begin();
        serving = true;
        lastReport = millis();
        Serial.printf("Monitor: http://%s/\n", WiFi.localIP().toString().c_str());
        if (MDNS.begin("vermicompost")) {
            MDNS.addService("http", "tcp", 80);
            Serial.println("Monitor: http://vermicompost.local/");
        }
    }
    server.handleClient();
    if (millis() - lastReport >= 10000) {
        lastReport = millis();
        Serial.printf("WiFi IP=%s RSSI=%ld dBm canal=%d HTTP=%lu\n",
                      WiFi.localIP().toString().c_str(), (long)WiFi.RSSI(),
                      (int)WiFi.channel(), httpRequests);
    }
}

static void beginWeb() {
    if (WIFI_SSID[0]) {
        server.on("/", HTTP_GET, []() {
            ++httpRequests;
            server.send_P(200, "text/html; charset=utf-8", PAGE);
        });
        server.on("/lecturas", HTTP_GET, []() {
            ++httpRequests;
            server.sendHeader("Cache-Control", "no-store");
            server.send(200, "text/plain; charset=utf-8", result);
        });
        WiFi.setHostname("vermicompost");
        // Mantener la radio activa durante la prueba de banco por USB.
        WiFi.setSleep(false);
        WiFi.mode(WIFI_STA);
        WiFi.begin(WIFI_SSID, WIFI_PASS);
        lastAttempt = millis();
    }
}
