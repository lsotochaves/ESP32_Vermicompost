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
static char result[320] = "Esperando la primera lectura…";

static const char PAGE[] PROGMEM = R"html(<!doctype html>
<html lang="es"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Sensores del lecho</title>
<style>
body{margin:10vh auto;padding:0 6%;max-width:44rem;background:#f4f7f2;color:#143d32;font:1rem system-ui}
h1{font-size:1.4rem}pre{font:500 1.35rem/2 system-ui;white-space:pre-wrap}
</style>
<h1>Vermicompost · Sensores del lecho</h1>
<pre id="data">Esperando la primera lectura…</pre>
<small id="time"></small>
<script>
const data = document.getElementById('data'), stamp = document.getElementById('time');
async function update() {
  const controller = new AbortController();
  const timeout = setTimeout(() => controller.abort(), 3000);
  try {
    const response = await fetch('/lecturas', {cache:'no-store', signal:controller.signal});
    if (!response.ok) throw Error();
    data.textContent = (await response.text()).split(' | ').join('\n');
    stamp.textContent = 'Actualizado a las ' + new Date().toLocaleTimeString();
  } catch {
    data.textContent = 'Sin conexión con el ESP32. Reintentando…';
    stamp.textContent = '';
  } finally {
    clearTimeout(timeout);
    setTimeout(update, 1000);
  }
}
update();
</script></html>)html";

static void handleWiFi() {
    if (!WIFI_SSID[0]) return;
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
        Serial.printf("Monitor: http://%s/\n", WiFi.localIP().toString().c_str());
        if (MDNS.begin("vermicompost")) {
            MDNS.addService("http", "tcp", 80);
            Serial.println("Monitor: http://vermicompost.local/");
        }
    }
    server.handleClient();
}

static void beginWeb() {
    if (WIFI_SSID[0]) {
        server.on("/", HTTP_GET, []() {
            server.send_P(200, "text/html; charset=utf-8", PAGE);
        });
        server.on("/lecturas", HTTP_GET, []() {
            server.sendHeader("Cache-Control", "no-store");
            server.send(200, "text/plain; charset=utf-8", result);
        });
        WiFi.mode(WIFI_STA);
        WiFi.setHostname("vermicompost");
        WiFi.begin(WIFI_SSID, WIFI_PASS);
        lastAttempt = millis();
    }
}
