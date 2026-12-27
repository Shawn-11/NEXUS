#include "services/settings_store.h"
#include "config.h"
#include <Preferences.h>

namespace {
Preferences preferences;
int brightness = Config::DEFAULT_BRIGHTNESS;
bool wifiEnabled = true;
}

void loadSettings() {
    preferences.begin("nexus", false);
    brightness = constrain(preferences.getInt("brightness", Config::DEFAULT_BRIGHTNESS),
                           Config::MIN_BRIGHTNESS, Config::MAX_BRIGHTNESS);
    wifiEnabled = preferences.getBool("wifi", true);
}

void saveSettings() {
    preferences.putInt("brightness", brightness);
    preferences.putBool("wifi", wifiEnabled);
}

void resetSettings() { preferences.clear(); }

int getBrightness() { return brightness; }
void setBrightness(int value) {
    brightness = constrain(value, Config::MIN_BRIGHTNESS, Config::MAX_BRIGHTNESS);
}

bool isWiFiEnabled() { return wifiEnabled; }
void setWiFiEnabled(bool enabled) { wifiEnabled = enabled; }
