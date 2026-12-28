# NEXUS

**Two terminals. One connected system.**

NEXUS is an ESP32-based dual-terminal communication and productivity system that combines real-time computer telemetry, everyday productivity tools, wireless messaging and Morse code communication into a compact hardware platform.

Designed around a modular architecture, NEXUS explores embedded systems, wireless communication, hardware integration and human-machine interaction through two independent yet interconnected devices.


![NEXUS-T1 and NEXUS-T2 prototypes](Docs/NEXUS-Overview.webp)

[T1 demo](Docs/NEXUS-T1%20Demo.mp4) • [T2 demo](Docs/NEXUS-T2%20Demo.mp4) • [ESP-NOW demo](Docs/ESPNOW%20Demo.MOV)

## Terminals

NEXUS-T1 • ESP32 NodeMCU-32S with SSD1306 OLED display  
NEXUS-T2 • ESP32S with LCD1602 display

Both terminals provide identical core functionality while featuring interfaces adapted to their respective display technologies.

Each terminal operates independently and communicates directly with the other through ESP-NOW.


## Features

Dashboard • Centralised system overview  
Monitor • Real-time Mac CPU, memory and storage telemetry  
Clock • Time and date display  
Stopwatch • Elapsed time measurement  
Focus • Productivity and focus timer  
Settings • Device configuration and preferences  
Receive • Wireless message reception  
Send • Wireless message composition and transmission  
Morse Translator • Bidirectional text and Morse code conversion


## Wireless Communication

NEXUS uses ESP-NOW to establish direct peer-to-peer communication between both terminals without requiring an external Wi-Fi router or internet connection.

The communication system supports bidirectional messaging, Morse code encoding and decoding, and physical button-based input.


## System Architecture

NEXUS-T1 • Independent OLED-based terminal  
NEXUS-T2 • Independent LCD-based terminal  
ESP-NOW • Direct wireless communication between terminals  
Shared Firmware • Common communication logic and Morse codec  
Python Companion • Mac system telemetry collection and distribution

The modular architecture separates hardware drivers, application logic, communication services and user interfaces, allowing both terminals to maintain consistent functionality across different hardware configurations.


## Technologies

Microcontrollers • ESP32  
Firmware • C++ and Arduino  
Companion Software • Python  
Wireless Communication • ESP-NOW and Wi-Fi  
Display Technologies • SSD1306 OLED and LCD1602  
Development Environment • Visual Studio Code and PlatformIO  
Version Control • Git and GitHub


## Repository Structure

Firmware/ • Terminal firmware, shared libraries and companion software  
PCB & Schematics/ • Electronic schematics and hardware documentation  
CAD/ • Mechanical design documentation  
Docs/ • Project photographs and video and Flowchart of project
BOM.csv • Bill of materials  
CHANGELOG.md • Project version history  
LICENSE • Open-source licence  
NEXUS.code-workspace • Development workspace


## Setup

### 1. Hardware

- Assemble T1 and T2 according to the [T1 schematic](PCB%20%26%20Schematics/NEXUS-T1%20Schematics.png) and [T2 schematic](PCB%20%26%20Schematics/NEXUS-T2%20Schematics.png).
- Both terminals use three pushbuttons connected between GPIO25 (UP), GPIO26 (SELECT), GPIO27 (DOWN) and GND. The firmware uses internal pull-up resistors.
- T1 uses a 3.3 V SPI OLED (SCL → GPIO18, SDA → GPIO23, RES → GPIO16, DC → GPIO17, CS → GPIO21).
- T2 uses an LCD1602 I2C backpack (SDA → GPIO21, SCL → GPIO22). If powering the backpack with 5 V, use suitable I2C level shifting so the ESP32 GPIO remains at 3.3 V. Check the wiring before powering either board.
- Power the terminals using appropriate 5 V USB supplies. For portable use, use a regulated supply.

### 2. Download and flash the firmware

Install [Visual Studio Code](https://code.visualstudio.com/) and the PlatformIO IDE extension.

Clone the repository:

```bash
git clone https://github.com/Shawn-11/NEXUS.git
cd NEXUS
```

1. Open `NEXUS.code-workspace` in VS Code.
2. Connect T1 by USB, using a data-capable cable.
3. In PlatformIO, select **NEXUS-T1 → main → General → Build**, then **Upload**.
4. Repeat the process for **NEXUS-T2 → main**, with T2 connected.
5. Both terminals should show their boot animation and main menu. If needed, use the serial monitor at 115200 baud.

The T1 `test` environment is for hardware diagnostics only. Use the `main` environment for normal operation.

### 3. Optional Wi-Fi and Mac telemetry

Offline messaging does not need Wi-Fi credentials. For internet time and the Mac System Monitor:

1. Copy each terminal's `include/secrets.example.h` to `include/secrets.h` if it does not already exist.
2. Set `WIFI_SSID`, `WIFI_PASSWORD`, `MAC_IP` and `MAC_PORT` in both local files. Use the same 2.4 GHz Wi-Fi network and the Mac's local IP (default port: 8765).
3. From the repository root, prepare and run the companion on your Mac:

```bash
cd Firmware/companion
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
python main.py
```

4. Keep the companion running, enable Wi-Fi on both terminals, and build/upload the configured firmware again. Open **System Monitor** to view the Mac telemetry.

Do not commit `secrets.h` or share your Wi-Fi password. Use a trusted local network.

## Usage

### Basic controls

| Button | Function |
| --- | --- |
| UP | Move up / previous item |
| SELECT | Open / confirm |
| DOWN | Move down / next item |
| Any two buttons together | Back / exit |

### Wireless messaging (ESP-NOW)

1. On both terminals, open **Settings → Wi-Fi** and disable Wi-Fi for offline communication. The firmware is configured to use channel 6 in offline mode.
2. Check **Settings → Network Info** and confirm the radio channel matches on both devices. Alternatively, connect both to the same 2.4 GHz access point.
3. Open **Send** on one terminal and choose **Morse key** or **Text input**.
4. Compose your message, hold DOWN to finish, then press SELECT on the review screen to transmit.
5. On the other terminal, open **Receive**, select the message, and press SELECT to switch between text and Morse. UP and DOWN scroll through longer messages.
6. A delivery acknowledgement confirms receipt by another terminal. If no acknowledgement is received, check power and channel settings, then press SELECT to retry.

ESP-NOW messages are not encrypted or authenticated. Do not send sensitive information. The inbox retains the last eight messages in RAM, so restarting the terminal clears it.

### Morse Translator

Open **Morse Translator** and choose the input mode using UP/DOWN, then press SELECT.

| Mode | UP | SELECT | DOWN |
| --- | --- | --- | --- |
| Morse input | Tap: confirm letter; hold: space | Tap: dot; hold (300 ms or longer): dash | Tap: delete; hold: finish |
| Text input | Previous character | Tap: add; hold: delete | Tap: next character; hold: finish |
| Result | Previous chunk | Tap: toggle text/Morse; hold: edit | Next chunk |

In Morse mode, letters also commit automatically after 600 ms idle; a word separator is inserted at the next keypress after 1,200 ms idle. Other long holds default to 650 ms.

For the full firmware structure, button mappings and configuration options, see [Firmware README](Firmware/README-Firmware.md).

## Project Objectives

NEXUS was developed to explore the integration of embedded hardware and software through a practical, interconnected system.

The project demonstrates modular firmware development, wireless communication, hardware abstraction, Morse code processing and real-time computer telemetry across two different hardware platforms.

## Use of ChatGPT

The original firmware code I worked on was written in large chunks, mainly in `main.cpp`. ChatGPT was used to help reorganise the code into individual files and folders, separating the apps, drivers, services and UI to make the project easier to maintain and expand. It also assisted with later firmware integration and debugging.

## Author

Shawn

GitHub • [Shawn-11](https://github.com/Shawn-11)

## Licence

NEXUS is an open-source project released under the MIT License. See [LICENSE](LICENSE) for details.