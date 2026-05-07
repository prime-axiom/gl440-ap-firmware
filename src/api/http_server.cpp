/*
 * OEPL-compatible HTTP API — stub
 *
 * Full endpoint list: see README.md / docs/oepl-api.md
 * Reference: OpenEPaperLink/OpenEPaperLink ESP32_AP-Flasher
 */

#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include "http_server.h"
#include "../db/tag_db.h"

static AsyncWebServer server(80);

void http_server_init()
{
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *req) {
        req->send(200, "text/plain", "gl440-ap OK");
    });

    server.on("/sysinfo", HTTP_GET, [](AsyncWebServerRequest *req) {
        JsonDocument doc;
        doc["currtime"]    = (unsigned long)millis() / 1000;
        doc["heap"]        = ESP.getFreeHeap();
        doc["recordcount"] = tag_db_count();
        doc["rssi"]        = WiFi.RSSI();
        doc["apstate"]     = 1;
        doc["runstate"]    = 2;
        doc["uptime"]      = millis() / 1000;

        String out;
        serializeJson(doc, out);
        req->send(200, "application/json", out);
    });

    server.on("/get_db", HTTP_GET, [](AsyncWebServerRequest *req) {
        String out = tag_db_to_json();
        req->send(200, "application/json", out);
    });

    /* TODO: /imgupload, /tag_cmd, /save_cfg, /led_flash, /current/<MAC>.raw */

    server.begin();
}
