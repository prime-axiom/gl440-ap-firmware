/*
 * UART bridge to CC2510 radio co-processor
 *
 * ESP32 Serial2 (default pins: RX=GPIO16, TX=GPIO17) ↔ CC2510 P0_2/P0_3
 * Baud: 115200, 8N1, no level shifter needed (both 3.3 V)
 *
 * Stub — implement UART framing in Phase 2.
 */

#include <Arduino.h>
#include "radio_bridge.h"

void radio_bridge_init()
{
    Serial2.begin(115200);
}

void radio_bridge_tick()
{
    /* TODO: read frames from Serial2, dispatch to tag_db + ws_server */
}
