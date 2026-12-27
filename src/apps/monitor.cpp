#include "apps/apps.h"
#include "drivers/display.h"
#include "services/telemetry.h"

namespace {
int monitorPage = 0;
}

void drawSystemMonitor() {
    display.clearBuffer();

    MacStats stats = getMacStats();

    drawHeader(
        "MAC MONITOR",
        stats.online ? "ONLINE" : "OFFLINE"
    );

    display.setFont(u8g2_font_5x7_tr);

    if (!stats.online) {

        drawCentered("Mac unavailable", 28);
        drawCentered("Check companion service", 39);
        drawCentered("and Wi-Fi connection", 48);

        drawFooter("Any 2 buttons: EXIT");

        display.sendBuffer();
        return;
    }

    char value[24];

    if (monitorPage == 0) {

        display.drawStr(2, 21, "CPU");

        snprintf(value, sizeof(value), "%.1f%%", stats.cpu);
        drawRight(value, 21);

        drawProgressBar(2, 24, 124, 9, stats.cpu);

        display.drawStr(2, 41, "RAM");

        snprintf(value, sizeof(value), "%.1f%%", stats.ram);
        drawRight(value, 41);

        drawProgressBar(2, 44, 124, 8, stats.ram);

    } else {

        display.drawStr(2, 23, "BATTERY");

        if (stats.battery >= 0) {
            snprintf(
                value,
                sizeof(value),
                "%.0f%%",
                stats.battery
            );
        } else {
            snprintf(value, sizeof(value), "N/A");
        }

        drawRight(value, 23);

        display.drawStr(2, 35, "STORAGE FREE");

        snprintf(
            value,
            sizeof(value),
            "%.1f GB",
            stats.storage
        );

        drawRight(value, 35);

        display.drawStr(2, 47, "POWER");

        drawRight(
            stats.battery < 0
                ? "N/A"
                : stats.charging
                    ? "AC"
                    : "BATTERY",
            47
        );
    }

    drawControls(
        "PREV",
        monitorPage == 0 ? "1/2" : "2/2",
        "NEXT"
    );

    display.sendBuffer();
}

bool handleMonitor(const InputEvents& input) {
    if (input.up || input.down) {
        monitorPage = 1 - monitorPage;
        return true;
    }
    return false;
}
