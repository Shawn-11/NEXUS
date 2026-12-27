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