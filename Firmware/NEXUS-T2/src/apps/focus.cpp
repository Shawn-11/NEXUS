#include "apps/apps.h"
#include "drivers/display.h"
#include "config.h"

namespace {

enum FocusState {
    FOCUS_READY,
    FOCUS_RUNNING,
    FOCUS_PAUSED,
    FOCUS_COMPLETE
};

FocusState focusState = FOCUS_READY;

int focusMinutes = Config::DEFAULT_FOCUS_MINUTES;

unsigned long focusRemaining =
    Config::DEFAULT_FOCUS_MINUTES * 60000UL;

unsigned long focusStartedAt = 0;

unsigned long getFocusRemaining() {

    if (focusState != FOCUS_RUNNING)
        return focusRemaining;

    unsigned long elapsed =
        millis() - focusStartedAt;

    if (elapsed >= focusRemaining)
        return 0;

    return focusRemaining - elapsed;
}

void resetFocus() {
    focusState = FOCUS_READY;

    focusRemaining =
        (unsigned long)focusMinutes * 60000UL;
}

void adjustFocus(int change) {

    if (focusState != FOCUS_READY)
        return;

    focusMinutes = constrain(
        focusMinutes + change,
        1,
        120
    );

    focusRemaining =
        (unsigned long)focusMinutes * 60000UL;
}

void toggleFocus() {

    switch (focusState) {

        case FOCUS_READY:
        case FOCUS_PAUSED:

            focusStartedAt = millis();
            focusState = FOCUS_RUNNING;
            break;

        case FOCUS_RUNNING:

            focusRemaining = getFocusRemaining();

            focusState = focusRemaining == 0
                ? FOCUS_COMPLETE
                : FOCUS_PAUSED;

            break;

        case FOCUS_COMPLETE:

            resetFocus();
            break;
    }
}

}

bool updateFocus() {

    if (focusState == FOCUS_RUNNING &&
        getFocusRemaining() == 0) {

        focusRemaining = 0;
        focusState = FOCUS_COMPLETE;

        return true;
    }

    return false;
}

void appFocus(const InputEvents& input) {

    if (focusState == FOCUS_READY) {

        if (input.up || upAutoRepeat())
            adjustFocus(1);

        if (input.down || downAutoRepeat())
            adjustFocus(-1);

    } else if (
        input.down &&
        focusState == FOCUS_PAUSED
    ) {
        resetFocus();
    }

    if (input.select)
        toggleFocus();

    if (focusState == FOCUS_COMPLETE) {

        displayScreen(
            (millis() / 500) % 2 == 0
                ? "FOCUS COMPLETE"
                : "",
            "SELECT: Dismiss"
        );

        return;
    }

    const char* status[] = {
        "FOCUS READY",
        "FOCUS RUNNING",
        "FOCUS PAUSED",
        "FOCUS DONE"
    };

    unsigned long seconds =
        (getFocusRemaining() + 999) / 1000;

    char timer[17];

    snprintf(
        timer,
        sizeof(timer),
        "%02lu:%02lu",
        seconds / 60,
        seconds % 60
    );

    displayScreen(status[focusState], timer);
}