#include "apps/apps.h"
#include "drivers/display.h"
#include "services/network.h"

void drawClock() {
    display.clearBuffer();

    drawHeader("CLOCK", wifiStatus());

    struct tm timeInfo;

    if (readLocalTime(timeInfo)) {

        char clockText[16];
        char dateText[24];
        char dayText[16];

        strftime(
            clockText,
            sizeof(clockText),
            "%H:%M:%S",
            &timeInfo
        );

        strftime(
            dateText,
            sizeof(dateText),
            "%d %b %Y",
            &timeInfo
        );

        strftime(
            dayText,
            sizeof(dayText),
            "%A",
            &timeInfo
        );

        display.setFont(u8g2_font_helvB18_tr);
        drawCentered(clockText, 33);

        display.setFont(u8g2_font_6x10_tr);
        drawCentered(dateText, 44);

        display.setFont(u8g2_font_5x7_tr);
        drawCentered(dayText, 52);

    } else {

        display.setFont(u8g2_font_6x10_tr);
        drawCentered("Synchronising...", 32);

        display.setFont(u8g2_font_5x7_tr);
        drawCentered("Waiting for network time", 44);
    }

    drawFooter("Any 2 buttons: EXIT");

    display.sendBuffer();
}
