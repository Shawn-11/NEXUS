# Firmware

The next repository layout keeps both terminals as independent PlatformIO projects.

| Path | Purpose | Status |
| --- | --- | --- |
| NEXUS-T1/ | Existing SSD1306 OLED terminal and Mac telemetry | Currently tracked at the repository root; migration pending |
| NEXUS-T2/ | LCD1602, three-button diagnostics and future Morse terminal | Local development; source sync pending |
| shared/ | Common Morse codec and future radio protocol | Reserved |
| companion/ | Python Mac telemetry server | Currently tracked at the repository root; migration pending |

Use each terminal's own `platformio.ini`. Open both terminal folders in a VS Code multi-root workspace and use each project's Build, Upload and Monitor buttons. Never upload to the wrong board.

Keep `secrets.h`, virtual environments, build caches and local credentials out of Git. Move the existing firmware rather than recreating or replacing it. No additional firmware is included in this documentation-only change.
