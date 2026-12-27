# Firmware

NEXUS consists of two independent ESP32-based PlatformIO projects. Both terminals share the same core functionality, with dedicated hardware drivers and user interfaces adapted to their respective displays.

## Directory Structure

NEXUS-T1/ • Terminal 1 — SSD1306 OLED display  
NEXUS-T2/ • Terminal 2 — LCD1602 display  
shared/ • Shared Morse codec, communication protocol and reusable logic  
companion/ • Python-based Mac telemetry server

## Application Pages

Both terminals support nine application pages:

Dashboard • General system overview  
Monitor • Real-time Mac system telemetry  
Clock • Time and date display  
Stopwatch • Elapsed time measurement  
Focus • Productivity and focus timer  
Settings • Device configuration and preferences  
Receive • Incoming message reception and display  
Send • Message composition and transmission  
Morse Translator • Bidirectional text and Morse code conversion

## Software Architecture

apps/ • Individual application logic  
drivers/ • Display and button interfaces  
services/ • Connectivity, telemetry and persistent settings  
ui/ • Menu rendering and navigation  
include/ • Header files and hardware configuration  
src/ • Firmware source code  
lib/ • Project-specific libraries  
test/ • Firmware testing and diagnostics

## Shared Firmware

Morse Codec • Morse encoding and decoding  
Communication Protocol • Message formatting, transmission and reception  
Input Processing • Button events and Morse input timing  
Common Utilities • Reusable functions across both terminals

## Development Environment

Microcontroller • ESP32  
Framework • Arduino  
Firmware Language • C++  
Build System • PlatformIO  
IDE • Visual Studio Code  
Wireless Protocol • ESP-NOW  
Companion Language • Python

## Build and Upload

Open `NEXUS.code-workspace` in Visual Studio Code. Each terminal maintains an independent `platformio.ini` configuration.

Build • Compile the selected terminal's firmware  
Upload • Flash the firmware onto the corresponding ESP32  
Monitor • Access serial output and diagnostic information

Ensure the correct terminal is selected and the corresponding ESP32 is connected before uploading.

## Configuration

config.h • Hardware pin assignments and firmware parameters  
secrets.h • Local network credentials  
platformio.ini • Board configuration, dependencies and build settings  
secrets.example.h • Credential configuration template

Local credentials, virtual environments and generated build files are excluded from version control.

## First Run

Build and upload each terminal separately through its PlatformIO **main** environment. The T1 **test** environment is for OLED and button diagnostics only.

No credentials are needed for offline direct messaging. For Mac telemetry and internet time, copy `include/secrets.example.h` to `include/secrets.h` in each terminal and fill in the same 2.4 GHz Wi-Fi network and the Mac's local IP. Start `companion/main.py` with the dependencies in `companion/requirements.txt`. Use a trusted local network only.

For direct messaging both devices must share the same radio channel. Set Settings → Wi-Fi to disabled on both for the fixed offline channel 6, or connect both to the same 2.4 GHz access point. Wi-Fi disabled means internet/telemetry disabled, not ESP-NOW disabled. Settings → Network Info displays the radio channel. AP reconnect scans can briefly interrupt messaging. Messages and ACKs are not encrypted or authenticated; do not send private information.

T2 detects its LCD at 0x27 or 0x3F and reports detection in the 115200-baud serial monitor. The backlight is enabled at boot, even if it was previously turned off. Confirm the LCD I2C interface uses ESP32-safe logic levels (3.3 V on ESP32 SDA/SCL, with appropriate level shifting for a 5 V backpack).

## Controls

UP / SELECT / DOWN • GPIO 25 / 26 / 27

Any two buttons together • Back / exit (no individual release action)

Dashboard, Clock, Stopwatch, Focus, Monitor and Settings retain the original T1 navigation and functions.

Send and Morse Translator start with a choice of Morse-key or text input:

| Input | UP | SELECT | DOWN |
|---|---|---|---|
| Morse | Tap: confirm letter; hold: space | Tap: dot; hold 300 ms or more: dash | Tap: delete; hold: finish |
| Text | Previous character | Tap: add; hold: delete | Tap: next character; hold: finish |
| Review (Send) | Previous chunk | Tap: send; hold: edit | Next chunk |
| Result (Translator) | Previous chunk | Tap: toggle text/Morse; hold: edit | Next chunk |
| Inbox | Previous message | Open | Next message |
| Message viewer | Previous chunk | Tap: toggle text/Morse; hold: inbox | Next chunk |

Morse input also commits a letter after 600 ms idle and inserts an automatic word separator at the next keypress after 1,200 ms idle. Timing is configurable in `shared/NexusComms/src/morse_input.h`; other long holds default to 650 ms in `comms_ui.cpp`.

Select after a failed delivery to retry. A delivered status means at least one other terminal acknowledged the message, not that a person read it. Receive stores the eight most recent messages during the current power session. A new message can arrive while another application is open.

The 16-character content window can be paged with UP and DOWN when reviewing a message or translation. Morse supports A–Z, 0–9 and the punctuation . , ? ! / - @.
