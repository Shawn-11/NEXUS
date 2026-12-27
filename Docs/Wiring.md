# Wiring reference

Disconnect USB power before changing wires. All grounds within a terminal are common. Check pin labels on the actual boards, not merely a generic board picture.

## T1 — original terminal

| Component signal | GPIO / power |
| --- | --- |
| OLED CLK | 18 |
| OLED DATA / MOSI | 23 |
| OLED RES | 16 |
| OLED DC | 17 |
| OLED CS | 21 |
| OLED VCC | 3.3 V (confirm module rating) |
| OLED GND | GND |
| UP button | 25, switch to GND |
| SELECT button | 26, switch to GND |
| DOWN button | 27, switch to GND |

The GPIO mapping above is verified against the published firmware's `include/config.h`. Buttons use internal pull-ups. T1's existing hardware is unchanged. No additional loads should be attached without checking the supply.

## T2 — secondary terminal

| Component signal | GPIO / power |
| --- | --- |
| LCD SDA | 21, via bidirectional I²C level shifter |
| LCD SCL | 22, via bidirectional I²C level shifter |
| LCD VCC | 5 V rated USB-derived supply, after verifying the board's VIN/5V pin |
| LCD GND | GND |
| Level shifter LV / HV | 3.3 V / 5 V |
| Morse button | 25, switch to GND |
| Delete button | 26, switch to GND |
| Send button | 27, switch to GND |
| GPIO33 | Reserved for buzzer; disconnected |

**T2 electrical status:** The I²C scan returned `0x27` at 3.3 V, all three buttons worked, and the LCD displayed correctly during a 5 V test. An I²C ACK is not proof the display is correctly initialised. The backpack's pull-up voltage has not been measured. Do not repeat the direct 5 V connection with SDA/SCL attached; use a suitable bidirectional level shifter and verify the board supply. No buzzer is installed.

See the [wiring schematics](../PCB/README.md). The T2 schematic is the proposed safe final arrangement, not a claim that its level shifter has already been fitted.

## Test checklist

- Verify T1's menu, OLED and all buttons.
- Check T2 I²C address, visible text and short/long button presses after addressing its electrical interface.
- Keep the reserved buzzer GPIO disconnected until an appropriate driver is available.
- Test the radio protocol only once both terminals' hardware and firmware are ready.
