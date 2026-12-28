# NEXUS

**Two terminals. One connected system.**

NEXUS is an ESP32-based dual-terminal communication and productivity system that combines real-time computer telemetry, everyday productivity tools, wireless messaging and Morse code communication into a compact hardware platform.

Designed around a modular architecture, NEXUS explores embedded systems, wireless communication, hardware integration and human-machine interaction through two independent yet interconnected devices.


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