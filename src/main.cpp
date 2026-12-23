#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>

// Hardware configuration
#define OLED_CLK 18
#define OLED_DATA 23
#define OLED_RES 16
#define OLED_DC 17
#define OLED_CS 21

#define BTN_UP 25
#define BTN_SELECT 26
#define BTN_DOWN 27

U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display(
    U8G2_R0,
    OLED_CLK,
    OLED_DATA,
    OLED_CS,
    OLED_DC,
    OLED_RES
);

// Centre text horizontally
void drawCentered(const char* text, int y) {
    int x = (128 - display.getStrWidth(text)) / 2;
    display.drawStr(x, y, text);
}

// Startup animation
void bootAnimation() {
    const char* logo = "NEXUS";

    display.setFont(u8g2_font_helvB18_tr);

    int logoX = (128 - display.getStrWidth(logo)) / 2;

    // Progressive logo reveal
    for (int i = 0; i <= 5; i++) {
        display.clearBuffer();

        char visible[6] = {};
        memcpy(visible, logo, i);

        display.drawStr(logoX, 33, visible);
        display.sendBuffer();

        delay(120);
    }

    delay(300);

    // Loading sequence
    for (int progress = 0; progress <= 100; progress += 2) {
        display.clearBuffer();

        display.setFont(u8g2_font_helvB18_tr);
        drawCentered("NEXUS", 26);

        display.setFont(u8g2_font_5x7_tr);

        if (progress < 25)
            drawCentered("INITIALISING CORE", 39);
        else if (progress < 50)
            drawCentered("CONFIGURING DISPLAY", 39);
        else if (progress < 75)
            drawCentered("CONFIGURING INPUT", 39);
        else
            drawCentered("STARTING INTERFACE", 39);

        display.drawFrame(9, 46, 110, 7);
        display.drawBox(11, 48, progress * 106 / 100, 3);

        char percentage[8];
        snprintf(percentage, sizeof(percentage), "%d%%", progress);

        drawCentered(percentage, 63);

        display.sendBuffer();
        delay(30);
    }

    delay(200);
}

// Standby interface
void drawStandby() {
    display.clearBuffer();

    display.setFont(u8g2_font_helvB14_tr);
    drawCentered("NEXUS", 20);

    display.drawHLine(8, 27, 112);

    display.setFont(u8g2_font_6x10_tr);
    drawCentered("SYSTEM ONLINE", 42);

    display.setFont(u8g2_font_5x7_tr);
    drawCentered("FIRMWARE V0.2.0", 59);

    display.sendBuffer();
}

void setup() {
    Serial.begin(115200);

    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_SELECT, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);

    display.begin();

    bootAnimation();
    drawStandby();
}

void loop() {
    // Future interface logic
}