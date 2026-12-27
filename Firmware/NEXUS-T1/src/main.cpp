
#include "config.h"
#include <radio.h>
#include "drivers/buttons.h"
#include "drivers/display.h"
#include "services/network.h"
#include "services/settings_store.h"
#include "services/telemetry.h"
#include "ui/navigation.h"

bool bootComplete = false;

void setup() {
    Serial.begin(Config::SERIAL_BAUD);

    beginButtons();
    loadSettings();
    beginDisplay(getBrightness());

    startWiFi();
    if (!NexusRadio::begin()) Serial.println("NEXUS: radio init pending");

    if (!beginTelemetry())
        Serial.println("NEXUS: Telemetry task failed");

    beginBootAnimation();
}

void loop() {
    updateWiFi();
    NexusRadio::update();

    if (!bootComplete) {
        bootComplete = updateBootAnimation();

        if (bootComplete)
            Serial.println("NEXUS " NEXUS_VERSION " ONLINE");
    } else {
        updateInterface();
    }

    delay(1);
}
