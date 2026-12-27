#include "apps/apps.h"
#include "drivers/display.h"
#include "services/network.h"

void drawDashboard() {
    display.clearBuffer();

    drawHeader("DASHBOARD", wifiStatus());

    struct tm timeInfo;

    char clockText[16] = "--:--";

    if (readLocalTime(timeInfo)) {
        strftime(
            clockText,
            sizeof(clockText),
            "%H:%M",
            &timeInfo
        );
    }

    display.setFont(u8g2_font_helvB18_tr);
    drawCentered(clockText, 34);

    display.setFont(u8g2_font_5x7_tr);

    unsigned long uptime = millis() / 1000;

    char text[32];

    snprintf(
        text,
        sizeof(text),
        "UP: %02lu:%02lu:%02lu",
        uptime / 3600,
        (uptime / 60) % 60,
        uptime % 60
    );

    display.drawStr(2, 43, text);

    snprintf(
        text,
        sizeof(text),
        "FREE HEAP: %lu KB",
        (unsigned long)(ESP.getFreeHeap() / 1024)
    );

    display.drawStr(2, 51, text);

    drawFooter("Any 2 buttons: EXIT");

    display.sendBuffer();
}
