#pragma once

#include <Arduino.h>
#include "drivers/buttons.h"

void appDashboard(const InputEvents& input);

void appStopwatch(const InputEvents& input);

void appFocus(const InputEvents& input);
bool updateFocus();

void appMonitor(const InputEvents& input);
void appClock(const InputEvents& input);
void appSettings(const InputEvents& input);

void appReceive(const InputEvents& input);
void appSend(const InputEvents& input);
void appMorse(const InputEvents& input);

void openSettings();
bool backSettings();
void openComms(uint8_t page);
