# NEXUS

ESP32 desktop companion with a 128 × 64 SSD1306 OLED, three buttons and a Python Mac telemetry server. V0.9.0 is a firmware refactor; existing apps and hardware remain as in V0.8.0.

## Hardware (production firmware)

| SSD1306 / button | ESP32 GPIO |
| --- | --- |
| CLK | 18 |
| DATA / MOSI | 23 |
| RES | 16 |
| DC | 17 |
| CS | 21 |
| UP | 25 |
| SELECT | 26 |
| DOWN | 27 |

The hardware diagnostic now uses the same UP/DOWN mapping as the production firmware. No wiring changes are required if V0.8.0 worked on your device.

## Build

Install PlatformIO and keep your existing ignored `secrets.h` in `include/` or `src/`. For a fresh checkout, copy `include/secrets.example.h` to `include/secrets.h` and configure your Wi-Fi credentials and the Mac's LAN IP. Do not commit credentials.

```sh
pio run -e main
pio run -e main -t upload
pio device monitor -b 115200
```

To build the independent hardware diagnostic instead, use `pio run -e test`. Upload it only if you want to temporarily replace the main firmware.

## Companion

Run from the project root (activate your existing Python virtual environment first if you have one):

```sh
python3 -m pip install -r companion/requirements.txt
python3 companion/main.py
```

The companion serves CPU, memory, battery, storage and charging status on `/stats` (port 8765 by default). Use the printed local IPv4 address in `MAC_IP` and keep the ESP32 and computer on the same trusted network. The service is intended for local use, not public Internet exposure.

## Firmware structure

- `include/config.h`: shared GPIO configuration, version and timing defaults.
- `src/main.cpp`: hardware/service initialisation and main loop only.
- `src/drivers/`: OLED drawing helpers and debounced button/chord processing.
- `src/services/`: persistent settings, Wi-Fi/NTP and background telemetry.
- `src/ui/`: shared menu scrolling, navigation, screen scheduling.
- `src/apps/`: the six app renderers and their private state.
- `src/test.cpp`: independent OLED/button diagnostic.

The three-button UI is unchanged: UP / SELECT / DOWN; press any two together to return. Wi-Fi settings and brightness retain the original NVS namespace and keys, so saved preferences survive upgrades.

## V0.9.0 regression checklist

1. Build both PlatformIO environments.
2. Flash `main` and check the boot animation and all six menu items.
3. Verify button direction, scrolling, wraparound and two-button exit (without an extra release event).
4. Check dashboard and clock with Wi-Fi enabled and disabled.
5. Check stopwatch start/pause/resume/lap/reset; exit and reopen while running.
6. Check focus timer adjustment, pause/resume/reset and completion while on another screen.
7. Run the companion and check both monitor pages. Stop/restart it and verify offline/online.
8. Check brightness adjustment and persistence after reboot, Wi-Fi toggle, network/system info and restart.
9. Only when willing to erase stored NEXUS preferences, test factory reset.
10. If desired, flash diagnostics to verify GPIOs; restore main afterwards.

V1.0.0 should follow only after these physical-device tests, with reliability and interface improvements tested on the existing hardware.
