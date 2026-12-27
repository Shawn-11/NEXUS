#include "apps/apps.h"
#include "drivers/display.h"
#include <comms_ui.h>
void openComms(AppId app) {
    NexusUi::open(app==AppId::Receive?NexusUi::App::Receive:
                 app==AppId::Send?NexusUi::App::Send:NexusUi::App::Translate);
}
void appComms(const InputEvents& in) {
    NexusUi::Screen screen=NexusUi::update({in.up,in.select,in.down,isSelectHeld(),
        in.upDuration,in.selectDuration,in.downDuration});
    display.clearBuffer();
    drawHeader(screen.title.c_str(),"");
    display.setFont(u8g2_font_6x10_tr);
    drawCentered(screen.content.c_str(),34);
    display.setFont(u8g2_font_5x7_tr);
    String help=screen.help;
    display.drawStr(2,45,help.substring(0,24).c_str());
    display.drawStr(2,53,help.substring(24).c_str());
    drawFooter("Any 2 buttons: EXIT");
    display.sendBuffer();
}
