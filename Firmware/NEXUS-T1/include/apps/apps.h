#pragma once

#include "drivers/buttons.h"

enum class AppId { Menu = -1, Dashboard, Clock, Stopwatch, Focus, Monitor, Settings };

void drawDashboard();
void drawClock();

void drawStopwatch();
bool handleStopwatch(const InputEvents& input);
unsigned long stopwatchRefreshInterval();

void drawFocusTimer();
bool handleFocus(const InputEvents& input);
bool updateFocus();
unsigned long focusRefreshInterval();

void drawSystemMonitor();
bool handleMonitor(const InputEvents& input);

void drawSettings();
bool handleSettings(const InputEvents& input);
void openSettings();
bool backSettings();
unsigned long settingsRefreshInterval();
