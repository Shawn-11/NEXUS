#include "services/network.h"
#include "services/settings_store.h"
#include "services/local_config.h"
#include "config.h"
#include <WiFi.h>
#include <esp_wifi.h>
#include <radio.h>

namespace {
unsigned long lastWiFiRetry=0;
bool connecting=false;
void offlineChannel() {
    WiFi.setAutoReconnect(false);
    WiFi.disconnect(false, false);
    esp_wifi_set_channel(NexusRadio::OFFLINE_CHANNEL, WIFI_SECOND_CHAN_NONE);
}
}
void startWiFi() {
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);
    configTime(Config::UTC_OFFSET_SECONDS,0,"pool.ntp.org","time.google.com");
    if(!isWiFiEnabled() || !WIFI_SSID[0]) {
        stopWiFi();
        return;
    }
    WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
    connecting=true;
    lastWiFiRetry=millis();
}
void stopWiFi() {
    connecting=false;
    // Keep the STA radio running for direct ESP-NOW.
    WiFi.mode(WIFI_STA);
    offlineChannel();
}
void updateWiFi() {
    if(!isWiFiEnabled() || !WIFI_SSID[0]) {
        if(NexusRadio::channel()!=NexusRadio::OFFLINE_CHANNEL)
            esp_wifi_set_channel(NexusRadio::OFFLINE_CHANNEL,WIFI_SECOND_CHAN_NONE);
        return;
    }
    if(WiFi.status()==WL_CONNECTED) {
        connecting=false;
        return;
    }
    unsigned long elapsed=millis()-lastWiFiRetry;
    if(connecting && elapsed>=10000) {
        offlineChannel();
        connecting=false;
    }
    if(!connecting && NexusRadio::channel()!=NexusRadio::OFFLINE_CHANNEL)
        esp_wifi_set_channel(NexusRadio::OFFLINE_CHANNEL,WIFI_SECOND_CHAN_NONE);
    if(elapsed>=Config::WIFI_RETRY_MS) {
        WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
        connecting=true;
        lastWiFiRetry=millis();
    }
}
const char* wifiStatus() {
    if(!isWiFiEnabled() || !WIFI_SSID[0]) return "OFF";
    return WiFi.status()==WL_CONNECTED?"WiFi":"NO WiFi";
}
bool readLocalTime(struct tm& timeInfo) {
    time_t now=time(nullptr);
    return now>=1700000000 && localtime_r(&now,&timeInfo)!=nullptr;
}
const char* companionHost(){return MAC_IP;}
