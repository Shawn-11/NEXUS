#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>

#include "config.h"

// Use the same GPIO mapping as the production firmware.

U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display(
    U8G2_R0,
    Config::OLED_CLK,
    Config::OLED_DATA,
    Config::OLED_CS,
    Config::OLED_DC,
    Config::OLED_RES
);

void setup() {
    Serial.begin(Config::SERIAL_BAUD);

    pinMode(Config::BTN_UP, INPUT_PULLUP);
    pinMode(Config::BTN_SELECT, INPUT_PULLUP);
    pinMode(Config::BTN_DOWN, INPUT_PULLUP);

    display.begin();

    Serial.println("NEXUS Hardware Diagnostics");
}

void loop() {
    bool up = digitalRead(Config::BTN_UP) == LOW;
    bool select = digitalRead(Config::BTN_SELECT) == LOW;
    bool down = digitalRead(Config::BTN_DOWN) == LOW;

    display.clearBuffer();

    display.setFont(u8g2_font_helvB14_tr);
    display.drawStr(0, 16, "NEXUS");

    display.drawHLine(0, 21, 128);

    display.setFont(u8g2_font_6x10_tr);

    display.drawStr(0, 34, up ?
        "UP:     PRESSED" : "UP:     READY");

    display.drawStr(0, 46, select ?
        "SELECT: PRESSED" : "SELECT: READY");

    display.drawStr(0, 58, down ?
        "DOWN:   PRESSED" : "DOWN:   READY");

    display.sendBuffer();

    delay(30);
}
