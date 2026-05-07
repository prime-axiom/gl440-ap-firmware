# gl440-ap-firmware

ESP32 access point firmware for GL440 e-ink price tags.

Implements the [OpenEPaperLink](https://github.com/OpenEPaperLink/OpenEPaperLink) HTTP/WebSocket API so the standard [HA HACS integration](https://github.com/OpenEPaperLink/Home_Assistant_Integration) works without modification.

Communicates with the CC2510 radio co-processor (in one GL440 acting as AP) via UART.

## Architecture

```
[Home Assistant]
   OEPL HACS Integration
         │ HTTP + WebSocket
         ▼
[ESP32-S3  —  this firmware]
   WLAN, web UI, image conversion
   OEPL-compatible API
         │ UART (115200)
         ▼
[CC2510 in AP-GL440]
   gl440-radio firmware
   2.4 GHz GFSK radio front-end
         │ RF
         ▼
[CC2510 in each client GL440]
   gl440-client firmware
```

## Hardware (AP unit)

- GL440 housing with CC2510 (radio co-processor, flashed with `gl440-radio` from [gl440-client-firmware](https://github.com/prime-axiom/gl440-client-firmware))
- ESP32-S3 (piggyback, USB or LiPo powered — CR2450 is not sufficient for ESP32)
- UART connection: ESP32 `Serial2` ↔ CC2510 `P0_2/P0_3`

## Toolchain

- [PlatformIO](https://platformio.org/) with Arduino-ESP32 core >= 3.0

### macOS Setup

```bash
pip3 install platformio
pio --version  # PlatformIO Core 6.x.x
```

### Build & Flash

```bash
pio run                    # build
pio run --target upload    # flash to ESP32 via USB
pio device monitor         # serial monitor
```

## Project Structure

```
src/
  main.cpp          # setup + loop
  api/
    http_server.cpp # OEPL HTTP endpoints
    ws_server.cpp   # OEPL WebSocket push
  radio/
    radio_bridge.cpp # UART bridge to CC2510
  image/
    converter.cpp   # JPEG → 2bpp BWR buffer
  db/
    tag_db.cpp      # tag registry (LittleFS)
platformio.ini
```

## OEPL API

The following endpoints are implemented to satisfy the HA integration:

| Method | Path | Description |
|---|---|---|
| GET | `/` | Health check |
| GET | `/sysinfo` | AP system status (JSON) |
| GET | `/get_db` | All registered tags (JSON array) |
| GET | `/current/<MAC>.raw` | Current image buffer for a tag |
| POST | `/imgupload` | Send image to tag (multipart: `mac`, `dither`, `file`) |
| POST | `/tag_cmd` | Tag command (`clear`, `refresh`, `reboot`, `scan`, `deepsleep`) |
| POST | `/save_cfg` | Save tag config (alias, content mode) |
| GET | `/led_flash` | Identify tag by LED pattern |
| WS | `/ws` | Push `sys` + `tags` updates |

## References

- [OpenEPaperLink ESP32_AP-Flasher](https://github.com/OpenEPaperLink/OpenEPaperLink/tree/master/ESP32_AP-Flasher) — API reference implementation
- [HA OEPL Integration](https://github.com/OpenEPaperLink/Home_Assistant_Integration)
- [CC2510 Datasheet (SWRS055G)](https://www.ti.com/lit/ds/symlink/cc2510.pdf)

## License

MIT
