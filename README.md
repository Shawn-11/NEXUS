# NEXUS

NEXUS is an ESP32-powered desktop companion featuring two models, the NEXUS-T1 and NEXUS-T2. Each model (the T stands for terminal) has all the same 9 functions that include: real-time computer telemetry, everyday productivity tools, wireless messaging and Morse code communication.

Both devices are made on BreadBoards with simple wiring which you can find in the schematics in the 'PCB & Schematics' section of this repository. The wires are connected via single-core solid wires for easy wiring throughout the entire breadboard. However, longer connections can be connected via male-to-male jumper wires for easy connections.

For WiFi connection and IP address to Mac are stored in a secrets.h file which I have hidden.
I have currently only programmed the live monitor for Mac.


![NEXUS-T1 and NEXUS-T2](Docs/NEXUS-Overview.webp)

## Terminals

NEXUS-T1 • ESP32 NodeMCU-32S with SSD1306 OLED Display  
NEXUS-T2 • ESP32S with LCD1602 display

Both terminals provide the same functionalities while featuring interfaces adapted to their respective display technologies.

Each terminal operates independently and communicates directly with the other through ESP-NOW and channels.


## Features (same on both) 

Dashboard • Centralised system overview  
Monitor • Real-time Mac CPU, memory and storage telemetry  
Clock • Time and date display  
Stopwatch • Time Measurement  
Focus • Productivity and focus timer  
Settings • Device configuration and preferences  
Receive • Wireless message reception (morse code)  
Send • Wireless message composition and transmission (morse code)  
Morse Translator • Bidirectional text and Morse code conversion


## Wireless Communication

NEXUS utilises ESP-NOW to establish a communication between both devices without needing additional WiFi.


## System Architecture

NEXUS-T1 • Independent OLED-based terminal  
NEXUS-T2 • Independent LCD-based terminal  
ESP-Now • Direct wireless communication between devices  
Shared Firmware • Common communication logic and Morse codec  
Python Companion • Mac system telemetry


## Technologies

Microcontrollers • NodeMCU-ESP32S & ESP32S  
Firmware • C++ and Arduino  
Companion Software • Python  
Wireless Comms • ESP-NOW and WiFi  
Displays • SSD1306 OLED and LCD1602  
Development Environment • Visual Studio Code & Platform IO  
Repository • Git & GitHub


## Repo Structure

Firmware/ • Terminal firmware, shared libraries and companion software (all the code)  
PCB & Schematics/ • Electronic schematics (PCB N/A)  
CAD/ • Design Documents (N/A)  
Docs/ • Project photographs, videos and flowchart  
BOM.csv • Bill of Materials  
CHANGELOG.md • Project version history  
LICENSE • Open-source license  
NEXUS.code-workspace • VSC Development workspace


## Setup

1. Hardware - Assemble T1 and T2 according to the schematics given in the pictures (inside PCB & Schematics folder)
2. Software - Clone the repository in VSC and PlatformIO IDE extension.
3. Open 'NEXUS.code-workspace' and Open Workspace.
4. In PlatformIO, select NEXUS-T1 → main → General → Build, then Upload.
5. Repeat the process for NEXUS-T2 → main, with T2 connected.
6. Copy each terminal's `include/secrets.example.h` to `include/secrets.h` if it does not already exist.
7. Set `WIFI_SSID`, `WIFI_PASSWORD`, `MAC_IP` and `MAC_PORT` in both local files. Use the same 2.4 GHz Wi-Fi network and the Mac's local IP (default port: 8765).
8. From the repository root, prepare and run the companion on your Mac:

```bash
cd Firmware/companion
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
python main.py
```
9. Keep the companion running, enable Wi-Fi on both terminals, and build/upload the configured firmware again. Open **System Monitor** to view the Mac telemetry.

Do not commit `secrets.h` or share your Wi-Fi password. Use a trusted local network.


## Basic Controls

Left Button: UP  
Centre Button: SELECT  
Right Button: DOWN  
Any two Buttons: BACK/EXIT


## Use of AI

The original firmware code I worked on was written in large chunks, mainly in `main.cpp`. ChatGPT was used to help reorganise the code into individual files and folders, separating the apps, drivers, services and UI to make the project easier to maintain and expand. It also assisted with later firmware integration and debugging.


## Author

Shawn

GitHub • [Shawn-11](https://github.com/Shawn-11)


## Licence

NEXUS is an open-source project released under the MIT License. See [LICENSE](LICENSE) for details. 
