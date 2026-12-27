#include "apps/apps.h"
#include "drivers/display.h"
#include "services/telemetry.h"

namespace {

int monitorPage = 0;

}

void appMonitor(const InputEvents& input) {

    if (input.up || input.down) {
        monitorPage = 1 - monitorPage;
    }

    MacStats stats = getMacStats();

    if (!stats.online) {

        displayScreen(
            "MAC OFFLINE",
            "Check companion"
        );

        return;
    }

    char top[24];
    char bottom[24];

    if (monitorPage == 0) {

        snprintf(
            top,
            sizeof(top),
            "CPU: %.1f%%",
            stats.cpu
        );

        snprintf(
            bottom,
            sizeof(bottom),
            "RAM: %.1f%%",
            stats.ram
        );

    } else {

        if (stats.battery >= 0) {

            snprintf(
                top,
                sizeof(top),
                "BAT: %.0f%% %s",
                stats.battery,
                stats.charging ? "AC" : "BAT"
            );

        } else {

            snprintf(
                top,
                sizeof(top),
                "BAT: N/A"
            );

        }

        snprintf(
            bottom,
            sizeof(bottom),
            "FREE: %.1f GB",
            stats.storage
        );
    }

    displayScreen(top, bottom);
}