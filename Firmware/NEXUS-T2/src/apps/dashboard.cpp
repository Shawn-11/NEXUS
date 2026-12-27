#include "apps/apps.h"
#include "config.h"
#include "drivers/display.h"
#include "services/network.h"

namespace {

uint8_t dashboardPage = 0;

}

void appDashboard(const InputEvents& input) {

    if (input.up || input.down) {
        dashboardPage = 1 - dashboardPage;
    }

    if (dashboardPage == 0) {

        struct tm timeInfo;

        char clockText[8] = "--:--";

        if (readLocalTime(timeInfo)) {

            strftime(
                clockText,
                sizeof(clockText),
                "%H:%M",
                &timeInfo
            );
        }

        char top[17];
        char bottom[17];

        snprintf(
            top,
            sizeof(top),
            "%-5s %10s",
            clockText,
            wifiStatus()
        );

        unsigned long uptime = millis() / 1000;

        snprintf(
            bottom,
            sizeof(bottom),
            "UP: %02lu:%02lu:%02lu",
            uptime / 3600,
            (uptime / 60) % 60,
            uptime % 60
        );

        displayScreen(top, bottom);

    } else {

        char heapText[17];

        snprintf(
            heapText,
            sizeof(heapText),
            "%lu KB",
            (unsigned long)(ESP.getFreeHeap() / 1024)
        );

        displayScreen("FREE HEAP", heapText);
    }
}