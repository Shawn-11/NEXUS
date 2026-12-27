# Changelog

## V1.2.2 — Dual-terminal integration

- Nine matching application pages across T1 and T2.
- Shared Morse input, bidirectional translation, message composition and receive inbox.
- ESP-NOW direct messaging with acknowledgements, retries and offline channel 6.
- T2 LCD detection, automatic retry and visible backlight on startup.
- Optional local Wi-Fi credentials and preserved Mac telemetry integration.
- Firmware integration checked with host tests; physical ESP32 upload and radio/display verification remain necessary.

## V0.9.0

- Modular firmware architecture with separate drivers, services, UI and app modules.
- Centralised GPIO mapping and settings.
- Preserved standalone diagnostic and Python Mac companion.
- Reduced the original main entry point to a small setup/loop module.

## V0.8.0

- OLED dashboard, clock, stopwatch, focus timer, Mac monitor and settings.
- Persistent preferences, accelerated button input and live Mac telemetry.
