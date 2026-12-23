#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>

// OLED pin assignments
#define OLED_CLK 18
#define OLED_DATA 23
#define OLED_RES 16
#define OLED_DC 17
#define OLED_CS 21

// Button pin assignments
#define BTN_UP 27
#define BTN_SELECT 26
#define BTN_DOWN 25

U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display(
    U8G2_R0,
    OLED_CLK,
    OLED_DATA,
    OLED_CS,
    OLED_DC,
    OLED_RES
);

void setup() {
    Serial.begin(115200);

    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_SELECT, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);

    display.begin();

    Serial.println("NEXUS Hardware Diagnostics");
}

void loop() {
    bool up = digitalRead(BTN_UP) == LOW;
    bool select = digitalRead(BTN_SELECT) == LOW;
    bool down = digitalRead(BTN_DOWN) == LOW;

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