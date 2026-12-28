# Firmware

Both NEXUS terminals run independent ESP32 firmware, sharing the same core functions with different display interfaces.

## Structure

NEXUS-T1/ • SSD1306 OLED terminal  
NEXUS-T2/ • LCD1602 terminal  
shared/ • Morse codec and ESP-NOW communication  
companion/ • Python-based Mac telemetry server  

## Firmware Organisation

apps/ • Application logic  
drivers/ • Hardware interfaces  
services/ • Networking, telemetry and settings  
ui/ • Menu and navigation  
include/ • Configuration and header files  
src/ • Firmware source code  

## Build and Upload

Open `NEXUS.code-workspace` in VS Code with PlatformIO installed. Select the corresponding terminal's `main` environment, then build and upload.

For detailed setup and usage instructions, refer to the [main README](../README.md).