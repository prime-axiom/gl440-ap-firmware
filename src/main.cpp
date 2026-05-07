/*
 * gl440-ap-firmware — main entry point
 *
 * Phase 0 skeleton: WiFi + serial up, stubs for everything else.
 */

#include <Arduino.h>
#include <WiFiManager.h>
#include "api/http_server.h"
#include "api/ws_server.h"
#include "radio/radio_bridge.h"
#include "db/tag_db.h"

void setup()
{
    Serial.begin(115200);
    Serial.println("gl440-ap booting...");

    WiFiManager wm;
    wm.autoConnect("GL440-AP");

    Serial.print("WiFi connected, IP: ");
    Serial.println(WiFi.localIP());

    tag_db_init();
    radio_bridge_init();
    http_server_init();
    ws_server_init();

    Serial.println("gl440-ap ready");
}

void loop()
{
    radio_bridge_tick();
    ws_server_push();
}
