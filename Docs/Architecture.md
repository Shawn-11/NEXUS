# System architecture

Architecture describes how the hardware, firmware and companion fit together: what each part does, which interfaces connect them and where messages travel.

![NEXUS system architecture](Images/NEXUS-Architecture.png)

## Implemented baseline

- T1 handles local applications, the OLED, button input and persistent preferences.
- Its Wi-Fi service connects to the Mac companion for local HTTP telemetry and network time.
- T2 has locally tested button duration measurements and I²C backpack detection; the safe LCD interface remains pending.

## Planned communication layer

T1 and T2 will use a common Morse codec and a packet protocol over ESP-NOW. Each device should be able to enter a message locally, decode and display received messages, report delivery status and measure link performance. The network channel and coexistence with T1's Wi-Fi connection will need testing.

The local web communications dashboard is a later addition, not an implemented feature. It may exchange message history and link diagnostics through the Mac companion.

## Software boundaries

- Device-specific drivers: display, buttons and GPIO mapping.
- Shared code: Morse and message protocol (planned).
- Application logic: menus, local tools and communications.
- Companion: Mac system telemetry today; message dashboard later.

The diagram is a design illustration, not evidence of finished radio communication.
