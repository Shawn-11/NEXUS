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

unsigned long focusRemaining = Config::DEFAULT_FOCUS_MINUTES * 60000UL;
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
        (unsigned long)focusMinutes * 60000;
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
        (unsigned long)focusMinutes * 60000;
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
    if (focusState == FOCUS_RUNNING && getFocusRemaining() == 0) {
        focusRemaining = 0;
        focusState = FOCUS_COMPLETE;
        return true;
    }
    return false;
}

void drawFocusTimer() {
    display.clearBuffer();

    const char* status[] = {
        "READY",
        "RUNNING",
        "PAUSED",
        "DONE"
    };

    drawHeader("FOCUS", status[focusState]);

    if (focusState == FOCUS_COMPLETE) {

        if ((millis() / 500) % 2 == 0) {
            display.drawBox(0, 16, 128, 34);
            display.setDrawColor(0);
        }

        display.setFont(u8g2_font_helvB14_tr);
        drawCentered("COMPLETE!", 37);

        display.setDrawColor(1);

        drawFooter("SELECT to dismiss");

        display.sendBuffer();
        return;
    }

    unsigned long remaining = getFocusRemaining();

    unsigned long seconds =
        (remaining + 999) / 1000;

    char timer[24];

    snprintf(
        timer,
        sizeof(timer),
        "%02lu:%02lu",
        seconds / 60,
        seconds % 60
    );

    display.setFont(u8g2_font_helvB18_tr);
    drawCentered(timer, 36);

    unsigned long total =
        (unsigned long)focusMinutes * 60000;

    float progress =
        (total - remaining) * 100.0f / total;

    drawProgressBar(9, 43, 110, 8, progress);

    switch (focusState) {

        case FOCUS_READY:
            drawControls("+1 MIN", "START", "-1 MIN");
            break;

        case FOCUS_RUNNING:
            drawControls("---", "PAUSE", "---");
            break;

        case FOCUS_PAUSED:
            drawControls("---", "RESUME", "RESET");
            break;

        default:
            break;
    }

    display.sendBuffer();
}

bool handleFocus(const InputEvents& input) {
    bool changed = input.any();
    if (focusState == FOCUS_READY) {
        if (input.up || upAutoRepeat()) {
            adjustFocus(1);
            changed = true;
        }
        if (input.down || downAutoRepeat()) {
            adjustFocus(-1);
            changed = true;
        }
    } else if (input.down && focusState == FOCUS_PAUSED) {
        resetFocus();
        changed = true;
    }
    if (input.select) toggleFocus();
    return changed;
}

unsigned long focusRefreshInterval() {
    return focusState == FOCUS_RUNNING || focusState == FOCUS_COMPLETE ? 100 : 0;
}
