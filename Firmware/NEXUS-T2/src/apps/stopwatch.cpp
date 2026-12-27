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

void appStopwatch(const InputEvents& input) {

    if (input.select)
        toggleStopwatch();

    if (input.up && stopwatchRunning)
        recordLap();

    if (input.down && !stopwatchRunning)
        resetStopwatch();

    char elapsed[24];
    char lapTime[24];

    formatStopwatch(
        getStopwatchElapsed(),
        elapsed,
        sizeof(elapsed)
    );

    formatStopwatch(
        lastLapDuration,
        lapTime,
        sizeof(lapTime)
    );

    String top = stopwatchRunning
        ? "SW RUN "
        : "SW STOP ";

    top += elapsed;

    char bottom[32];

    snprintf(
        bottom,
        sizeof(bottom),
        "LAP %02u %s",
        lapCount,
        lapTime
    );

    displayScreen(top, bottom);
}