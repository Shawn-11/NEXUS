#pragma once

#include "config.h"

class MenuState {
public:
    int selected = 0;
    int offset = 0;

    void select(int index, int count) {
        if (count <= 0) { selected = offset = 0; return; }
        selected = (index % count + count) % count;
        if (selected < offset)
            offset = selected;
        if (selected >= offset + Config::VISIBLE_ITEMS)
            offset = selected - Config::VISIBLE_ITEMS + 1;
        const int maxOffset = count > Config::VISIBLE_ITEMS
            ? count - Config::VISIBLE_ITEMS : 0;
        if (offset > maxOffset)
            offset = maxOffset;
    }

    void move(int delta, int count) { select(selected + delta, count); }
};

void drawList(const char* title, const char* const items[], int count,
              const MenuState& menu);
