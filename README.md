# NEXUS

NEXUS is a modular ESP32 desktop companion and experimental two-terminal communications platform. Terminal 1 (T1) is the original OLED-based Mac telemetry device; Terminal 2 (T2) extends the project with a 16×2 LCD and three-button Morse input.

![NEXUS system architecture](Docs/Images/NEXUS-Architecture.png)

## Development status

| Feature | Status |
| --- | --- |
| T1 dashboard, clock, stopwatch, focus timer, Mac monitor and settings | Implemented in the V0.9.0 firmware |
| T1 non-blocking boot animation | Developed locally; not yet included in the public baseline |
| T2 ESP32, buttons and I²C diagnostic | Tested on the local prototype; source still to be synced |
| T2 5 V LCD interface | Display worked at 5 V; safe 3.3 V/5 V level shifting remains to be completed |
| Shared Morse encoder/decoder | Planned |
| Two-way ESP-NOW messaging and range testing | Planned |
| Web communications dashboard | Planned |

The two terminals are prototypes. A working end-to-end Morse communication demonstration is not yet available.

## Repository layout

The following is the target layout for the next repository migration:

```text
NEXUS/
├── Firmware/
│   ├── NEXUS-T1/
│   ├── NEXUS-T2/
│   ├── shared/
│   └── companion/
├── PCB/
├── CAD/
├── Docs/
│   └── Images/
├── BOM.csv
├── CHANGELOG.md
├── LICENSE
└── README.md
```

The current published V0.9.0 source still has its T1 PlatformIO project at the repository root and its Python companion in `companion/`. The local two-terminal workspace will be migrated without replacing its more recent firmware.

## Hardware and wiring

| | T1 | T2 |
| --- | --- | --- |
| Controller | ESP32 NodeMCU-32S | ESP32S 30-pin development board (XXSR69 marking) |
| Display | 128×64 SSD1306 SPI OLED | LCD1602 with I²C backpack |
| Controls | Three tactile pushbuttons | Three tactile pushbuttons |
| Power | USB | USB |
| Radio | Wi-Fi telemetry | ESP-NOW planned |

- [T1 wiring schematic](PCB/NEXUS-T1-Schematic.png)
- [T2 proposed safe wiring schematic](PCB/NEXUS-T2-Schematic.png)
- [Wiring reference and electrical notes](Docs/Wiring.md)
- [Bill of materials](BOM.csv)
- [Architecture and data flow](Docs/Architecture.md)

T2's LCD backpack responds at I²C address `0x27`. Do not directly connect a 5 V I²C pull-up to an ESP32 GPIO. The T2 schematic shows the intended bidirectional level-shifter arrangement, which has not yet been assembled. The buzzer, joystick, potentiometer and PIR are not installed.

## Build and flash

Install VS Code and the PlatformIO IDE extension.

1. For the published V0.9.0 baseline, open the repository root as a PlatformIO project. After migration, add both `Firmware/NEXUS-T1` and `Firmware/NEXUS-T2` to a VS Code multi-root workspace independently.
2. In T1, copy `include/secrets.example.h` to `include/secrets.h`; enter your own Wi-Fi and companion LAN settings. Never commit real credentials.
3. In the PlatformIO Project Tasks panel, select the intended terminal and `main` environment, then click **Build**.
4. Connect only the intended ESP32 via USB. Click **Upload** for that project, then **Monitor** if needed (115200 baud).
5. T1 has a separate `test` environment for physical OLED/button diagnostics. T2 currently uses a hardware diagnostic as its main firmware.

The two devices are independent PlatformIO projects; there is no need for another Git repository or a third root PlatformIO project after migration.

## Mac companion

From the directory containing the companion, activate the local Python virtual environment and run:

```sh
python -m pip install -r requirements.txt
python main.py
```

The server provides CPU, memory, battery, storage and charging status at `/stats` (port 8765 by default). T1 and the Mac must be on the same trusted network. Do not expose the server publicly. If the virtual environment is moved, recreate it locally.

## Project photographs

Actual assembled-device photographs are pending. See [photo checklist](Docs/Images/README.md). Diagrams in this repository represent the design and are not photos of a completed build.

## Fabrication

NEXUS currently uses hand-wired breadboard prototypes. No custom PCB or 3D-printed parts have been manufactured. See [PCB](PCB/README.md) and [CAD](CAD/README.md) for the applicable documentation.

## Roadmap

1. Finish the repository migration, T2 electrical interface and documentation.
2. Build the shared Morse engine and single-button input.
3. Establish two-way ESP-NOW messaging.
4. Measure delivery reliability, latency and practical range.
5. Add the local communications dashboard.
6. Complete physical testing, genuine project photos and the Voyage demonstration.

See [CHANGELOG.md](CHANGELOG.md) for history and [LICENSE](LICENSE) for licensing.
