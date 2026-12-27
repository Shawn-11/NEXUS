#include "services/network.h"
#include "services/settings_store.h"
#include "config.h"
#include "secrets.h"
#include <WiFi.h>

namespace {
unsigned long lastWiFiRetry = 0;
}

void startWiFi() {
    if (!isWiFiEnabled())
        return;

    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    configTime(
        Config::UTC_OFFSET_SECONDS,
        0,
        "pool.ntp.org",
        "time.google.com"
    );

    lastWiFiRetry = millis();
}

void stopWiFi() {
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
}

void updateWiFi() {
    if (!isWiFiEnabled())
        return;

    if (WiFi.status() != WL_CONNECTED &&
        millis() - lastWiFiRetry >= Config::WIFI_RETRY_MS) {

        lastWiFiRetry = millis();
        WiFi.reconnect();
    }
}

const char* wifiStatus() {
    if (!isWiFiEnabled())
        return "OFF";

    return WiFi.status() == WL_CONNECTED
        ? "WiFi"
        : "NO WiFi";
}

bool readLocalTime(struct tm &timeInfo) {
    time_t now = time(nullptr);

    if (now < 1700000000)
        return false;

    return localtime_r(&now, &timeInfo) != nullptr;
}

const char* companionHost() { return MAC_IP; }
