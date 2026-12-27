#pragma once

// One event per release; a two-button chord suppresses individual releases.
struct InputEvents {
    bool up = false;
    bool select = false;
    bool down = false;
    bool back = false;

    bool any() const { return up || select || down || back; }
};

void beginButtons();
InputEvents pollButtons();
bool upAutoRepeat();
bool downAutoRepeat();
