#include "ui/navigation.h"
#include "ui/menu.h"
#include "apps/apps.h"

namespace {
const char* const menuItems[] = {
    "Dashboard",
    "Clock",
    "Stopwatch",
    "Focus Timer",
    "System Monitor",
    "Settings"
};
constexpr int MENU_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);
static_assert(MENU_COUNT == static_cast<int>(AppId::Settings) + 1, "Menu/app mismatch");

MenuState mainMenu;
AppId activeApp = AppId::Menu;
bool needsRedraw = true;
unsigned long lastRefresh = 0;

void handleNavigation(const InputEvents& input) {
    if (input.back) {
        if (activeApp != AppId::Settings || backSettings())
            activeApp = AppId::Menu;
        needsRedraw = true;
        return;
    }

    switch (activeApp) {
        case AppId::Menu:
            if (input.up) mainMenu.move(-1, MENU_COUNT);
            if (input.down) mainMenu.move(1, MENU_COUNT);
            if (input.select) {
                activeApp = static_cast<AppId>(mainMenu.selected);
                if (activeApp == AppId::Settings) openSettings();
            }
            needsRedraw |= input.any();
            break;
        case AppId::Stopwatch:
            needsRedraw |= handleStopwatch(input);
            break;
        case AppId::Focus:
            needsRedraw |= handleFocus(input);
            break;
        case AppId::Monitor:
            needsRedraw |= handleMonitor(input);
            break;
        case AppId::Settings:
            needsRedraw |= handleSettings(input);
            break;
        default:
            break;
    }
}

unsigned long refreshInterval() {
    switch (activeApp) {
        case AppId::Dashboard:
        case AppId::Clock:
        case AppId::Monitor:
            return 1000;
        case AppId::Stopwatch: return stopwatchRefreshInterval();
        case AppId::Focus: return focusRefreshInterval();
        case AppId::Settings: return settingsRefreshInterval();
        default: return 0;
    }
}

void drawApplication() {
    switch (activeApp) {
        case AppId::Menu:
            drawList("NEXUS", menuItems, MENU_COUNT, mainMenu);
            break;
        case AppId::Dashboard: drawDashboard(); break;
        case AppId::Clock: drawClock(); break;
        case AppId::Stopwatch: drawStopwatch(); break;
        case AppId::Focus: drawFocusTimer(); break;
        case AppId::Monitor: drawSystemMonitor(); break;
        case AppId::Settings: drawSettings(); break;
    }
}
}

void updateInterface() {
    if (updateFocus()) {
        activeApp = AppId::Focus;
        mainMenu.select(static_cast<int>(AppId::Focus), MENU_COUNT);
        needsRedraw = true;
    }

    handleNavigation(pollButtons());
    const unsigned long now = millis();
    const unsigned long interval = refreshInterval();

    if (interval > 0 && now - lastRefresh >= interval)
        needsRedraw = true;

    if (needsRedraw) {
        needsRedraw = false;
        lastRefresh = now;
        drawApplication();
    }
}
