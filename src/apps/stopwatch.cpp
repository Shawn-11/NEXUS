#include "apps/apps.h"
#include "drivers/display.h"

namespace {
bool stopwatchRunning = false;

unsigned long stopwatchStart = 0;
unsigned long stopwatchAccumulated = 0;

unsigned long lastLapTotal = 0;
unsigned long lastLapDuration = 0;

unsigned int lapCount = 0;

unsigned long getStopwatchElapsed() {
    if (stopwatchRunning) {
        return stopwatchAccumulated
             + (millis() - stopwatchStart);
    }

    return stopwatchAccumulated;
}

void toggleStopwatch() {
    if (stopwatchRunning) {
        stopwatchAccumulated = getStopwatchElapsed();
        stopwatchRunning = false;
    } else {
        stopwatchStart = millis();
        stopwatchRunning = true;
    }
}

void resetStopwatch() {
    stopwatchRunning = false;

    stopwatchStart = 0;
    stopwatchAccumulated = 0;

    lastLapTotal = 0;
    lastLapDuration = 0;

    lapCount = 0;
}

void recordLap() {
    if (!stopwatchRunning)
        return;

    unsigned long elapsed = getStopwatchElapsed();

    lastLapDuration = elapsed - lastLapTotal;
    lastLapTotal = elapsed;

    lapCount++;
}

void formatStopwatch(
    unsigned long elapsed,
    char* buffer,
    size_t size
) {
    snprintf(
        buffer,
        size,
        "%02lu:%02lu.%02lu",
        elapsed / 60000,
        (elapsed / 1000) % 60,
        (elapsed / 10) % 100
    );
}
}

void drawStopwatch() {
    display.clearBuffer();

    drawHeader(
        "STOPWATCH",
        stopwatchRunning
            ? "RUNNING"
            : getStopwatchElapsed() > 0
                ? "PAUSED"
                : "READY"
    );

    char elapsed[24];

    formatStopwatch(
        getStopwatchElapsed(),
        elapsed,
        sizeof(elapsed)
    );

    display.setFont(u8g2_font_helvB18_tr);

    if (display.getStrWidth(elapsed) > 128)
        display.setFont(u8g2_font_helvB14_tr);

    drawCentered(elapsed, 36);

    display.setFont(u8g2_font_5x7_tr);

    char lap[16];
    char lapTime[24];

    snprintf(lap, sizeof(lap), "LAP %02u", lapCount);

    formatStopwatch(
        lastLapDuration,
        lapTime,
        sizeof(lapTime)
    );

    display.drawStr(2, 49, lap);
    drawRight(lapTime, 49);

    if (stopwatchRunning) {
        drawControls("LAP", "PAUSE", "---");
    } else {
        drawControls(
            "---",
            getStopwatchElapsed() > 0
                ? "RESUME"
                : "START",
            "RESET"
        );
    }

    display.sendBuffer();
}

bool handleStopwatch(const InputEvents& input) {
    if (input.select) toggleStopwatch();
    if (input.up && stopwatchRunning) recordLap();
    if (input.down && !stopwatchRunning) resetStopwatch();
    return input.any();
}

unsigned long stopwatchRefreshInterval() {
    return stopwatchRunning ? 40 : 0;
}
