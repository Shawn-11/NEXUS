#include <Arduino.h>

#include "config.h"
#include <radio.h>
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
    // Always recover a visible backlight on reset.
    setBrightness(255);
    setBacklight(true);

    startWiFi();
    if (!NexusRadio::begin()) Serial.println("NEXUS: radio init pending");

    if (!beginTelemetry()) {
        Serial.println("NEXUS: Telemetry task failed");
    }

    beginBootAnimation();
}

void loop() {

    updateWiFi();
    NexusRadio::update();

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