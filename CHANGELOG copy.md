# Changelog

## V0.0.1
- Started the NEXUS project.
- Tested the ESP32 and OLED connections.
- Fixed some incorrect wiring.
- Worked on cable management.

## V0.1.0
- Got the OLED and all 3 buttons working.
- Added a hardware diagnostic program.
- Separated the test code from the main firmware.

## V0.2.0
- Added the NEXUS boot animation.
- Added a basic standby interface.

## V0.3.0
- Added the main menu.
- Implemented button navigation.
- Added application switching.

## V0.4.0
- Added the Dashboard and Clock.
- Implemented Wi-Fi connectivity.
- Added automatic time synchronisation using NTP.

## V0.5.0
- Added Stopwatch.
- Implemented lap timing.
- Allowed the stopwatch to continue running in the background.

## V0.6.0
- Added Focus Timer.
- Added adjustable timer duration.
- Implemented the two-button exit gesture.

## V0.7.0
- Added Settings.
- Added brightness and Wi-Fi controls.
- Added persistent settings.
- Improved button input and hold-to-repeat controls.

## V0.8.0
- Added the Mac System Monitor.
- Created a Python companion program.
- Added live CPU, RAM, battery and storage telemetry.
- Completed the original 6 applications.

## V0.9.0
- Cleaned up the entire firmware.
- Separated the code into apps, drivers, services and UI.
- Reduced unnecessary code in main.cpp.
- Centralised hardware configurations.

## V1.0.0
- Improved the original NEXUS firmware.
- Reworked the boot animation.
- Kept the existing hardware unchanged.
- Prepared for further hardware expansion.

## V1.0.2
- Reorganised the GitHub repository.
- Separated T1 and T2 into independent PlatformIO projects.
- Added schematics, BOM and project documentation.
- Set up a shared VS Code workspace.

## V1.2.2
- Added NEXUS-T2 using an ESP32S and LCD1602.
- Brought the original 6 applications to T2.
- Added Send, Receive and Morse Translator to both terminals.
- Implemented ESP-NOW communication.
- Added text and Morse input.
- Added message acknowledgements and retries.
- Improved LCD initialisation.
- Updated project schematics and flowcharts.
- Started testing portable power and wireless communication.