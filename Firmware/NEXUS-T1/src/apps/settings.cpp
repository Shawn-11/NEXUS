#include "apps/apps.h"
#include "drivers/display.h"
#include "services/network.h"
#include "services/settings_store.h"
#include "ui/menu.h"
#include "config.h"
#include <WiFi.h>
#include <radio.h>

namespace {
const char* const settingsItems[] = {
    "Brightness",
    "Wi-Fi",
    "Network Info",
    "System Info",
    "Restart",
    "Factory Reset"
};
constexpr int SETTINGS_COUNT = sizeof(settingsItems) / sizeof(settingsItems[0]);
MenuState settingsMenu;
int settingsPage = -1;

void adjustBrightness(int amount) {
    setBrightness(getBrightness() + amount);
    display.setContrast(getBrightness());
}
}

void openSettings() { settingsPage = -1; }

// Return true when the entire Settings app should close.
bool backSettings() {
    saveSettings();
    if (settingsPage != -1) {
        settingsPage = -1;
        return false;
    }
    return true;
}

void drawSettings() {
    if (settingsPage == -1) {

        drawList(
            "SETTINGS",
            settingsItems,
            SETTINGS_COUNT,
            settingsMenu
        );

        return;
    }

    display.clearBuffer();

    char text[40];

    switch (settingsPage) {

        // Brightness
        case 0:

            drawHeader("BRIGHTNESS", "");

            snprintf(
                text,
                sizeof(text),
                "%d%%",
                getBrightness() * 100 / 255
            );

            display.setFont(u8g2_font_helvB18_tr);
            drawCentered(text, 36);

            drawProgressBar(
                9, 43, 110, 8,
                getBrightness() * 100.0f / 255
            );

            drawControls("+", "SAVE", "-");

            break;

        // Wi-Fi
        case 1:

            drawHeader("WI-FI", wifiStatus());

            display.setFont(u8g2_font_helvB18_tr);

            drawCentered(
                isWiFiEnabled() ? "ENABLED" : "DISABLED",
                36
            );

            drawFooter("SELECT to toggle");

            break;

        // Network information
        case 2:

            snprintf(text,sizeof(text),"%s CH%u",wifiStatus(),unsigned(NexusRadio::channel()));
            drawHeader("NETWORK", text);

            display.setFont(u8g2_font_5x7_tr);

            if (WiFi.status() == WL_CONNECTED) {

                display.drawStr(2, 22, "IP ADDRESS");

                String ip = WiFi.localIP().toString();

                display.drawStr(2, 32, ip.c_str());

                snprintf(
                    text,
                    sizeof(text),
                    "SIGNAL: %ld dBm",
                    (long)WiFi.RSSI()
                );

                display.drawStr(2, 42, text);

                snprintf(
                    text,
                    sizeof(text),
                    "MAC: %s",
                    companionHost()
                );

                display.drawStr(2, 51, text);

            } else {
                drawCentered("Direct link available", 35);
            }

            drawFooter("SELECT to return");

            break;

        // System information
        case 3:

            drawHeader("SYSTEM INFO", "");

            display.setFont(u8g2_font_5x7_tr);

            display.drawStr(
                2, 22,
                "FIRMWARE: " NEXUS_VERSION
            );

            snprintf(
                text,
                sizeof(text),
                "CPU: %u MHz",
                ESP.getCpuFreqMHz()
            );

            display.drawStr(2, 32, text);

            snprintf(
                text,
                sizeof(text),
                "FLASH: %lu MB",
                (unsigned long)(
                    ESP.getFlashChipSize() / 1048576
                )
            );

            display.drawStr(2, 42, text);

            snprintf(
                text,
                sizeof(text),
                "HEAP: %lu KB",
                (unsigned long)(
                    ESP.getFreeHeap() / 1024
                )
            );

            display.drawStr(2, 51, text);

            drawFooter("SELECT to return");

            break;

        // Restart confirmation
        case 4:

            drawHeader("RESTART", "");

            display.setFont(u8g2_font_6x10_tr);

            drawCentered("Restart NEXUS?", 33);

            drawControls("CANCEL", "YES", "CANCEL");

            break;

        // Factory reset confirmation
        case 5:

            drawHeader("FACTORY RESET", "");

            display.setFont(u8g2_font_6x10_tr);

            drawCentered("Reset preferences?", 30);

            display.setFont(u8g2_font_5x7_tr);

            drawCentered("Settings will be erased", 42);

            drawControls("CANCEL", "YES", "CANCEL");

            break;
    }

    display.sendBuffer();
}

bool handleSettings(const InputEvents& input) {
    bool changed = input.any();
    if (settingsPage == -1) {
        if (input.up) settingsMenu.move(-1, SETTINGS_COUNT);
        if (input.down) settingsMenu.move(1, SETTINGS_COUNT);
        if (input.select) settingsPage = settingsMenu.selected;
        return changed;
    }

    switch (settingsPage) {
        case 0:
            if (input.up || upAutoRepeat()) {
                adjustBrightness(10);
                changed = true;
            }
            if (input.down || downAutoRepeat()) {
                adjustBrightness(-10);
                changed = true;
            }
            if (input.select) {
                saveSettings();
                settingsPage = -1;
            }
            break;
        case 1:
            if (input.select) {
                setWiFiEnabled(!isWiFiEnabled());
                if (isWiFiEnabled()) startWiFi();
                else stopWiFi();
                saveSettings();
            }
            break;
        case 2:
        case 3:
            if (input.select) settingsPage = -1;
            break;
        case 4:
            if (input.up || input.down) settingsPage = -1;
            if (input.select) {
                saveSettings();
                ESP.restart();
            }
            break;
        case 5:
            if (input.up || input.down) settingsPage = -1;
            if (input.select) {
                resetSettings();
                ESP.restart();
            }
            break;
    }
    return changed;
}

unsigned long settingsRefreshInterval() { return settingsPage >= 1 ? 1000 : 0; }
