#include "drivers/display.h"
#include "config.h"

#include <SPI.h>
#include <cstring>

U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display(
    U8G2_R0,
    Config::OLED_CLK,
    Config::OLED_DATA,
    Config::OLED_CS,
    Config::OLED_DC,
    Config::OLED_RES
);

void beginDisplay(int brightness) {
    display.begin();
    display.setContrast(brightness);
}

void drawCentered(const char* text, int y) {
    int x = (Config::SCREEN_WIDTH - display.getStrWidth(text)) / 2;
    display.drawStr(x, y, text);
}

void drawRight(const char* text, int y) {
    display.drawStr(
        126 - display.getStrWidth(text),
        y,
        text
    );
}

void drawHeader(const char* title, const char* status) {
    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(2, 9, title);

    display.setFont(u8g2_font_5x7_tr);
    drawRight(status, 9);

    display.drawHLine(0, 12, Config::SCREEN_WIDTH);
}

void drawFooter(const char* text) {
    display.drawHLine(0, 54, Config::SCREEN_WIDTH);
    display.setFont(u8g2_font_5x7_tr);
    drawCentered(text, 63);
}

void drawControls(
    const char* left,
    const char* middle,
    const char* right
) {
    display.drawHLine(0, 54, Config::SCREEN_WIDTH);

    display.setFont(u8g2_font_5x7_tr);

    display.drawStr(2, 63, left);
    drawCentered(middle, 63);
    drawRight(right, 63);
}

void drawProgressBar(
    int x,
    int y,
    int width,
    int height,
    float percent
) {
    percent = constrain(percent, 0.0f, 100.0f);

    display.drawFrame(x, y, width, height);

    int fill = (width - 4) * percent / 100;

    if (fill > 0) {
        display.drawBox(
            x + 2,
            y + 2,
            fill,
            height - 4
        );
    }
}

void bootAnimation() {
    const char* logo = "NEXUS";

    display.setFont(u8g2_font_helvB18_tr);

    int logoX =
        (Config::SCREEN_WIDTH - display.getStrWidth(logo)) / 2;

    for (int i = 0; i <= 5; i++) {
        display.clearBuffer();

        char visible[6] = {};
        memcpy(visible, logo, i);

        display.drawStr(logoX, 33, visible);
        display.sendBuffer();

        delay(120);
    }

    delay(300);

    for (int progress = 0;
         progress <= 100;
         progress += 2) {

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

        drawProgressBar(9, 46, 110, 7, progress);

        char percentage[8];

        snprintf(
            percentage,
            sizeof(percentage),
            "%d%%",
            progress
        );

        drawCentered(percentage, 63);

        display.sendBuffer();
        delay(30);
    }

    delay(200);
}
