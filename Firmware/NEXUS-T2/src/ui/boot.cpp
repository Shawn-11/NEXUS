#include <Arduino.h>
#include "config.h"
#include "ui/boot.h"
#include "drivers/display.h"

static uint32_t bootStarted = 0;

constexpr uint32_t BOOT_DURATION = 2000;
constexpr uint32_t INTRO_DURATION = 300;
constexpr uint32_t READY_DURATION = 400;

void beginBootAnimation() {
    bootStarted = millis();

    displayScreen(
        DEVICE_NAME,
        "Initializing..."
    );
}

bool updateBootAnimation() {
    uint32_t elapsed = millis() - bootStarted;

    if (elapsed >= BOOT_DURATION) {
        return true;
    }

    if (elapsed < INTRO_DURATION) {
        return false;
    }

    if (elapsed >= BOOT_DURATION - READY_DURATION) {
        displayScreen(
            DEVICE_NAME,
            "System Ready"
        );

        return false;
    }

    uint32_t progress = elapsed - INTRO_DURATION;

    uint32_t duration =
        BOOT_DURATION - INTRO_DURATION - READY_DURATION;

    uint8_t filled = progress * 14 / duration;

    String bar = "[";

    for (uint8_t i = 0; i < 14; i++) {
        bar += (i < filled) ? '#' : ' ';
    }

    bar += "]";

    displayScreen(DEVICE_NAME, bar);

    return false;
}