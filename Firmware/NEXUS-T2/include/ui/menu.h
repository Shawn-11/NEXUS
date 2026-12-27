#pragma once

#include <Arduino.h>

enum class Page : uint8_t {
    DASHBOARD,
    CLOCK,
    STOPWATCH,
    FOCUS,
    MONITOR,
    SETTINGS,
    RECEIVE,
    SEND,
    MORSE_TRANSLATOR,
    COUNT
};

const char* getPageName(Page page);

void renderMenu(Page page);