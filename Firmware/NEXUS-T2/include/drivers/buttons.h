#pragma once

#include <Arduino.h>

struct InputEvents {

    bool up = false;
    bool select = false;
    bool down = false;
    bool back = false;

    uint32_t upDuration = 0;
    uint32_t selectDuration = 0;
    uint32_t downDuration = 0;

    bool any() const {
        return up || select || down || back;
    }
};

void beginButtons();

InputEvents pollButtons();

bool upAutoRepeat();
bool downAutoRepeat();
bool isSelectHeld();