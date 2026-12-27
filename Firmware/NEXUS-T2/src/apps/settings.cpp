#include "apps/apps.h"
#include "drivers/display.h"
#include "services/network.h"
#include "services/settings_store.h"
#include "config.h"

#include <WiFi.h>
#include <radio.h>

namespace {

const char* const settingsItems[] = {
    "Backlight",
    "Wi-Fi",
    "Network Info",
    "System Info",
    "Restart",
    "Factory Reset"
};

constexpr int SETTINGS_COUNT = 6;

int selected = 0;
int settingsPage = -1;
int infoPage = 0;

}

void openSettings() {
    settingsPage = -1;
}

bool backSettings() {

    saveSettings();

    if (settingsPage != -1) {
        settingsPage = -1;
        return false;
    }

    return true;
}

void appSettings(const InputEvents& input) {

    char top[32];
    char bottom[32];

    // Settings menu
    if (settingsPage == -1) {

        if (input.up) {
            selected =
                (selected + SETTINGS_COUNT - 1)
                % SETTINGS_COUNT;
        }

        if (input.down) {
            selected =
                (selected + 1)
                % SETTINGS_COUNT;
        }

        if (input.select) {
            settingsPage = selected;
            infoPage = 0;
        } else {

            snprintf(
                top,
                sizeof(top),
                "SETTINGS %d/%d",
                selected + 1,
                SETTINGS_COUNT
            );

            displayScreen(
                top,
                settingsItems[selected]
            );

            return;
        }

        // Prevent opening a page from also
        // activating its SELECT function.
        appSettings(InputEvents{});
        return;
    }

    switch (settingsPage) {

        // Backlight
        case 0:

            if (input.up) {
                setBrightness(255);
                setBacklight(true);
            }

            if (input.down) {
                setBrightness(0);
                setBacklight(false);
            }

            if (input.select) {
                saveSettings();
                settingsPage = -1;
                return;
            }

            displayScreen(
                "BACKLIGHT",
                getBrightness() > 0
                    ? "ON  UP/DOWN"
                    : "OFF UP/DOWN"
            );

            break;

        // Wi-Fi
        case 1:

            if (input.select) {

                setWiFiEnabled(!isWiFiEnabled());

                if (isWiFiEnabled())
                    startWiFi();
                else
                    stopWiFi();

                saveSettings();
            }

            displayScreen(
                isWiFiEnabled()
                    ? "WI-FI ENABLED"
                    : "WI-FI DISABLED",
                wifiStatus()
            );

            break;

        // Network information
        case 2:

            if (input.select) {
                settingsPage = -1;
                return;
            }

            if (input.up || input.down) {
                infoPage = (infoPage + 1) % 4;
            }

            if (WiFi.status() != WL_CONNECTED) {

                snprintf(bottom,sizeof(bottom),"Radio CH %u",unsigned(NexusRadio::channel()));
                displayScreen("WI-FI OFFLINE",bottom);

                break;
            }

            switch (infoPage) {

                case 0:

                    displayScreen(
                        "IP ADDRESS",
                        WiFi.localIP().toString()
                    );

                    break;

                case 1:

                    snprintf(
                        bottom,
                        sizeof(bottom),
                        "%ld dBm",
                        (long)WiFi.RSSI()
                    );

                    displayScreen(
                        "SIGNAL STRENGTH",
                        bottom
                    );

                    break;

                case 2:
                    displayScreen("COMPANION HOST", companionHost());
                    break;
                case 3:
                    snprintf(bottom,sizeof(bottom),"Channel %u",unsigned(NexusRadio::channel()));
                    displayScreen("ESP-NOW",bottom);
                    break;
            }

            break;

        // System information
        case 3:

            if (input.select) {
                settingsPage = -1;
                return;
            }

            if (input.up || input.down) {
                infoPage = (infoPage + 1) % 4;
            }

            switch (infoPage) {

                case 0:

                    displayScreen(
                        "FIRMWARE",
                        FIRMWARE_VERSION
                    );

                    break;

                case 1:

                    snprintf(
                        bottom,
                        sizeof(bottom),
                        "%u MHz",
                        ESP.getCpuFreqMHz()
                    );

                    displayScreen("CPU", bottom);

                    break;

                case 2:

                    snprintf(
                        bottom,
                        sizeof(bottom),
                        "%lu MB",
                        (unsigned long)(
                            ESP.getFlashChipSize()
                            / 1048576
                        )
                    );

                    displayScreen("FLASH", bottom);

                    break;

                case 3:

                    snprintf(
                        bottom,
                        sizeof(bottom),
                        "%lu KB",
                        (unsigned long)(
                            ESP.getFreeHeap() / 1024
                        )
                    );

                    displayScreen("FREE HEAP", bottom);

                    break;
            }

            break;

        // Restart
        case 4:

            if (input.up || input.down) {
                settingsPage = -1;
                return;
            }

            if (input.select) {
                saveSettings();
                ESP.restart();
            }

            displayScreen(
                "Restart NEXUS?",
                "SEL:YES UP:NO"
            );

            break;

        // Factory reset
        case 5:

            if (input.up || input.down) {
                settingsPage = -1;
                return;
            }

            if (input.select) {
                resetSettings();
                ESP.restart();
            }

            displayScreen(
                "Reset settings?",
                "SEL:YES UP:NO"
            );

            break;
    }
}