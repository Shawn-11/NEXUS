#include "ui/menu.h"
#include "drivers/display.h"

static const char* pageNames[] = {
    "Dashboard",
    "Clock",
    "Stopwatch",
    "Focus Timer",
    "System Monitor",
    "Settings",
    "Receive",
    "Send",
    "Morse Translator"
};

const char* getPageName(Page page) {
    uint8_t index = static_cast<uint8_t>(page);

    if (index >= static_cast<uint8_t>(Page::COUNT))
        return "Unknown";

    return pageNames[index];
}

void renderMenu(Page page) {
    String title = "NEXUS MENU ";

    title += String(static_cast<uint8_t>(page) + 1);
    title += "/";
    title += String(static_cast<uint8_t>(Page::COUNT));

    displayScreen(title, getPageName(page));
}