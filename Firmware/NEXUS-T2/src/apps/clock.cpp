#include "apps/apps.h"
#include "drivers/display.h"
#include "services/network.h"

void appClock(const InputEvents& input) {

    struct tm timeInfo;

    if (!readLocalTime(timeInfo)) {

        displayScreen(
            "Synchronising...",
            wifiStatus()
        );

        return;
    }

    char clockText[17];
    char dateText[17];

    strftime(
        clockText,
        sizeof(clockText),
        "    %H:%M:%S",
        &timeInfo
    );

    strftime(
        dateText,
        sizeof(dateText),
        "%a %d %b %Y",
        &timeInfo
    );

    displayScreen(clockText, dateText);
}