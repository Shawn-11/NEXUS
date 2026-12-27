#include <Arduino.h>

#include "config.h"
#include "drivers/buttons.h"
#include "drivers/display.h"

#include "services/network.h"
#include "services/settings_store.h"
#include "services/telemetry.h"

#include "ui/navigation.h"
#include "ui/boot.h"

static bool booting = true;

void setup() {

    Serial.begin(SERIAL_BAUD);

    beginButtons();

    loadSettings();

    beginDisplay();
    setBacklight(getBrightness() > 0);

    startWiFi();

    if (!beginTelemetry()) {
        Serial.println("NEXUS: Telemetry task failed");
    }

    beginBootAnimation();
}

void loop() {

    updateWiFi();

    if (booting) {

        pollButtons();

        if (updateBootAnimation()) {
            booting = false;
            beginNavigation();

            Serial.println(
                DEVICE_NAME " " FIRMWARE_VERSION " ONLINE"
            );
        }

    } else {

        updateNavigation();

    }

    delay(1);
}