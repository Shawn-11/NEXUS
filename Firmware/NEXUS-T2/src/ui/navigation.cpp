#include "ui/navigation.h"
#include "drivers/buttons.h"
#include "drivers/display.h"
#include "apps/apps.h"

static Page currentPage = Page::DASHBOARD;
static bool menuOpen = true;

static void renderApplication(
    const InputEvents& input
) {

    switch (currentPage) {

        case Page::DASHBOARD:
            appDashboard(input);
            break;

        case Page::STOPWATCH:
            appStopwatch(input);
            break;

        case Page::FOCUS:
            appFocus(input);
            break;

        case Page::CLOCK:
            appClock(input);
            break;

        case Page::MONITOR:
            appMonitor(input);
            break;

        case Page::SETTINGS:
            appSettings(input);
            break;

        case Page::RECEIVE:
            appReceive(input);
            break;
        case Page::SEND:
            appSend(input);
            break;
        case Page::MORSE_TRANSLATOR:
            appMorse(input);
            break;

        default:
            displayScreen(
                getPageName(currentPage),
                "2 Buttons: Back"
            );
            break;
    }
}

void beginNavigation() {
    currentPage = Page::DASHBOARD;
    menuOpen = true;

    renderMenu(currentPage);
}

void updateNavigation() {

    InputEvents input = pollButtons();

    if (updateFocus()) {
        currentPage = Page::FOCUS;
        menuOpen = false;
    }

    if (input.back) {

        if (!menuOpen &&
            currentPage == Page::SETTINGS) {

            if (!backSettings()) {
                renderApplication(InputEvents{});
                return;
            }
        }

        menuOpen = true;

        renderMenu(currentPage);
        return;
    }

    uint8_t index =
        static_cast<uint8_t>(currentPage);

    uint8_t count =
        static_cast<uint8_t>(Page::COUNT);

    if (menuOpen) {

        if (input.up)
            index = (index + count - 1) % count;

        if (input.down)
            index = (index + 1) % count;

        currentPage = static_cast<Page>(index);

        if (input.select) {

            menuOpen = false;

            if (currentPage == Page::SETTINGS) {
                openSettings();
            }

            if (currentPage >= Page::RECEIVE) openComms(static_cast<uint8_t>(currentPage));
            renderApplication(InputEvents{});

        } else {

            renderMenu(currentPage);
        }

        return;
    }

    renderApplication(input);
}

Page getCurrentPage() {
    return currentPage;
}

bool isMenuOpen() {
    return menuOpen;
}