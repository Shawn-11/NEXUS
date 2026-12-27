#include "apps/apps.h"
#include "drivers/display.h"
#include "ui/menu.h"
#include <comms_ui.h>
void openComms(uint8_t page) {
    NexusUi::open(page==static_cast<uint8_t>(Page::RECEIVE)?NexusUi::App::Receive:
        page==static_cast<uint8_t>(Page::SEND)?NexusUi::App::Send:NexusUi::App::Translate);
}
void renderComms(const InputEvents& in) {
    NexusUi::Screen screen=NexusUi::update({in.up,in.select,in.down,isSelectHeld(),
        in.upDuration,in.selectDuration,in.downDuration});
    displayScreen(screen.title,screen.content);
}
