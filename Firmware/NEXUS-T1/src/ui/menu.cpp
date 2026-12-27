#include "ui/menu.h"
#include "drivers/display.h"

void drawList(
    const char* title,
    const char* const items[],
    int count,
    const MenuState& menu
) {
    const int selected = menu.selected;
    const int offset = menu.offset;
    display.clearBuffer();

    char counter[24];

    snprintf(
        counter,
        sizeof(counter),
        "%d/%d",
        selected + 1,
        count
    );

    drawHeader(title, counter);

    display.setFont(u8g2_font_6x10_tr);

    for (int i = 0; i < Config::VISIBLE_ITEMS; i++) {

        int index = offset + i;

        if (index >= count)
            break;

        int y = 14 + i * 10;

        if (index == selected) {

            display.drawBox(0, y, 123, 10);

            display.setDrawColor(0);

            display.drawStr(3, y + 8, ">");
            display.drawStr(14, y + 8, items[index]);

            display.setDrawColor(1);

        } else {
            display.drawStr(14, y + 8, items[index]);
        }
    }

    if (count > Config::VISIBLE_ITEMS) {

        int thumb = 40 * Config::VISIBLE_ITEMS / count;

        int position =
            offset * (40 - thumb) / (count - Config::VISIBLE_ITEMS);

        display.drawVLine(126, 14, 40);

        display.drawBox(
            125,
            14 + position,
            3,
            thumb
        );
    }

    drawControls("UP", "SELECT", "DOWN");

    display.sendBuffer();
}
