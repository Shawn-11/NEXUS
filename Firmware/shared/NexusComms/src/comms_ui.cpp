#include "comms_ui.h"
#include "radio.h"
#include "morse.h"
#include "morse_input.h"

namespace NexusUi {
namespace {
constexpr uint32_t HOLD_MS=650;
constexpr unsigned WIDTH=16;
const char alphabet[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .,?!/-@";
enum class Stage { Choose, Compose, Review, Result, Sent, Inbox, Read };
App app=App::Receive;
Stage stage=Stage::Inbox;
bool textMode=false, showMorse=false;
unsigned cursor=0, offset=0;
uint8_t selected=0;
MorseInput morse;
String plain;
NexusRadio::Message reading{};
bool sendQueued=false;
String tail(const String& s) {
    return s.length()>WIDTH?s.substring(s.length()-WIDTH):s;
}
String page(const String& s) {
    return s.substring(offset,offset+WIDTH);
}
void scroll(const Input& in,const String& s) {
    if(in.up) offset=offset>=WIDTH?offset-WIDTH:0;
    if(in.down && offset+WIDTH<s.length()) offset+=WIDTH;
}
String value() {
    String s=textMode?plain:morse.getText(); s.trim(); return s;
}
String countLabel(const char* title,const String& text) {
    return String(title)+" "+String(offset/WIDTH+1)+"/"+String(max(1U,(text.length()+WIDTH-1)/WIDTH));
}
String channelLabel() {
    if(NexusRadio::ready()) return String("CH ")+String(NexusRadio::channel());
    return "Radio offline";
}
void finish() {
    if(!textMode) morse.commitCharacter();
    if(!value().length()) return;
    offset=0; showMorse=textMode;
    stage=app==App::Send?Stage::Review:Stage::Result;
}
}
void open(App next) {
    app=next; stage=app==App::Receive?Stage::Inbox:Stage::Choose;
    textMode=false; showMorse=false; cursor=offset=selected=0;
    morse.clear(); plain=""; sendQueued=false;
}
Screen update(const Input& in) {
    switch(stage) {
    case Stage::Choose:
        if(in.up||in.down) textMode=!textMode;
        if(in.select) stage=Stage::Compose;
        return {app==App::Send?"SEND: Input":"TRANSLATE: Input",
                textMode?"Text input":"Morse key","UP/DOWN, SELECT"};
    case Stage::Compose: {
        if(textMode) {
            if(in.down && in.downMs>=HOLD_MS) finish();
            else if(in.up) cursor=(cursor+sizeof(alphabet)-2)%(sizeof(alphabet)-1);
            else if(in.down) cursor=(cursor+1)%(sizeof(alphabet)-1);
            else if(in.select) {
                if(in.selectMs>=HOLD_MS) plain.remove(plain.length()?plain.length()-1:0);
                else if(plain.length()<MorseInput::MAX_TEXT) plain+=alphabet[cursor];
            }
            String pick=String("Pick: ")+(alphabet[cursor]==' '?String("SPACE"):String(alphabet[cursor]));
            return {pick,tail(plain),"SEL add/hold del; DN hold done"};
        }
        if(in.select) morse.press(in.selectMs);
        if(in.up) {
            morse.commitCharacter();
            if(in.upMs>=HOLD_MS) morse.insertSpace();
        }
        if(in.down) {
            if(in.downMs>=HOLD_MS) finish();
            else morse.backspace();
        }
        if(stage==Stage::Compose) morse.update(in.held);
        String title="SEL dot/dash";
        if(morse.getSymbols().length()) title=String("Key: ")+morse.getSymbols();
        return {title,tail(morse.getText()),"SEL dot/dash; DN hold done"};
    }
    case Stage::Review: {
        String s=value();
        scroll(in,s);
        if(in.select) {
            if(in.selectMs>=HOLD_MS) stage=Stage::Compose;
            else {sendQueued=NexusRadio::send(s); stage=Stage::Sent;}
        }
        return {countLabel("SEND?",s),page(s),"SEL send; hold edit"};
    }
    case Stage::Sent: {
        String state="Radio busy/off";
        if(sendQueued) switch(NexusRadio::status()) {
            case NexusRadio::SendState::Waiting: state="Sending..."; break;
            case NexusRadio::SendState::Delivered: state="Delivered (ACK)"; break;
            case NexusRadio::SendState::Failed: state="No ACK; retry"; break;
            default: break;
        }
        if(in.select && (!sendQueued || NexusRadio::status()!=NexusRadio::SendState::Waiting)) {
            if(!sendQueued) stage=Stage::Review;
            else if(NexusRadio::status()==NexusRadio::SendState::Failed) {
                if (!NexusRadio::retry()) stage=Stage::Review;
            } else open(App::Send);
        }
        return {state,channelLabel(),"SEL continue / retry"};
    }
    case Stage::Result: {
        if(in.select) {
            if(in.selectMs>=HOLD_MS) stage=Stage::Compose;
            else {showMorse=!showMorse;offset=0;}
        }
        String s=showMorse?Morse::encode(value()):value();
        scroll(in,s);
        return {countLabel(showMorse?"MORSE":"TEXT",s),page(s),"SEL toggle; hold edit"};
    }
    case Stage::Inbox: {
        uint8_t n=NexusRadio::count();
        if(!n) return {String("RECEIVE / ")+channelLabel(),"No messages yet","Listening in background"};
        if(selected>=n) selected=n-1;
        if(in.up) selected=(selected+n-1)%n;
        if(in.down) selected=(selected+1)%n;
        NexusRadio::Message m{};
        if(!NexusRadio::message(selected,m)) return {"RECEIVE","No messages yet",""};
        if(in.select) {reading=m;offset=0;showMorse=false;stage=Stage::Read;}
        return {String("INBOX ")+String(selected+1)+"/"+String(n),String(m.text).substring(0,WIDTH),"UP/DN browse; SEL read"};
    }
    case Stage::Read: {
        if(in.select) {
            if(in.selectMs>=HOLD_MS) stage=Stage::Inbox;
            else {showMorse=!showMorse;offset=0;}
        }
        String s=showMorse?Morse::encode(String(reading.text)):String(reading.text);
        scroll(in,s);
        return {countLabel(showMorse?"RX MORSE":"RX TEXT",s),page(s),"SEL toggle; hold inbox"};
    }
    }
    return {"NEXUS","",""};
}
}
