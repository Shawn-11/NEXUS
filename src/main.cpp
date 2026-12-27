#include "config.h"
#include "drivers/buttons.h"
#include "drivers/display.h"
#include "services/network.h"
#include "services/settings_store.h"
#include "services/telemetry.h"
#include "ui/navigation.h"

void setup() {
    Serial.begin(Config::SERIAL_BAUD);
    beginButtons();
    loadSettings();
    beginDisplay(getBrightness());
    startWiFi();
    bootAnimation();

    if (!beginTelemetry())
        Serial.println("NEXUS: telemetry task failed to start");

    Serial.println("NEXUS " NEXUS_VERSION " ONLINE");
}

void loop() {
    updateWiFi();
    updateInterface();
    delay(1);
}
