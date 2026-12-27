#include "radio.h"
#include "protocol.h"
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

namespace NexusRadio {
namespace {
using namespace NexusProtocol;
const uint8_t broadcast[6]={255,255,255,255,255,255};
uint8_t self[6]={};
bool initialized=false;
uint32_t session=0, sequence=0, lastAttempt=0, lastInit=0;
uint8_t attempts=0;
SendState state=SendState::Idle;
Packet outgoing{};
Message inbox[INBOX_CAPACITY]{};
uint8_t used=0;
struct Incoming { uint8_t sender[6]; Packet packet; };
QueueHandle_t queue=nullptr;

void onReceive(const uint8_t* sender, const uint8_t* data, int len) {
    Incoming incoming{};
    if(!queue || len<0 || !decode(data,size_t(len),incoming.packet)) return;
    memcpy(incoming.sender,sender,6);
    xQueueSend(queue,&incoming,0); // Wi-Fi task: no screen, heap strings or blocking.
}
bool transmit(const Packet& packet) {
    uint8_t buffer[HEADER+MAX_TEXT];
    size_t size=encode(packet,buffer);
    return initialized && size && esp_now_send(broadcast,buffer,size)==ESP_OK;
}
void process(const Incoming& in) {
    const Packet& p=in.packet;
    if(!memcmp(in.sender,self,6)) return;
    if(p.type==ACK) {
        if(state==SendState::Waiting && !memcmp(p.target,self,6) &&
           p.session==outgoing.session && p.id==outgoing.id)
            state=SendState::Delivered;
        return;
    }
    if(memcmp(p.target,broadcast,6)) return;
    bool duplicate=false;
    for(uint8_t i=0;i<used;++i)
        if(inbox[i].id==p.id && inbox[i].session==p.session &&
           !memcmp(inbox[i].sender,in.sender,6)) duplicate=true;
    if(!duplicate) {
        if(used<INBOX_CAPACITY) ++used;
        for(int i=used-1;i>0;--i) inbox[i]=inbox[i-1];
        inbox[0].session=p.session; inbox[0].id=p.id;
        memcpy(inbox[0].sender,in.sender,6);
        memcpy(inbox[0].text,p.text,p.length+1);
        Serial.printf("NEXUS RX: %u chars\n",unsigned(p.length));
    }
    Packet ack{};
    ack.type=ACK; ack.session=p.session; ack.id=p.id;
    memcpy(ack.target,in.sender,6);
    transmit(ack);
}
}
bool begin() {
    if(initialized) return true;
    lastInit=millis();
    if(!queue) queue=xQueueCreate(8,sizeof(Incoming));
    if(!queue) return false;
    if(esp_wifi_get_mac(WIFI_IF_STA,self)!=ESP_OK) return false;
    if(esp_now_init()!=ESP_OK) return false;
    esp_now_peer_info_t peer{};
    memcpy(peer.peer_addr,broadcast,6);
    peer.channel=0; // use radio's current channel
    peer.ifidx=WIFI_IF_STA; peer.encrypt=false;
    if(esp_now_add_peer(&peer)!=ESP_OK || esp_now_register_recv_cb(onReceive)!=ESP_OK) {
        esp_now_deinit(); return false;
    }
    session=esp_random();
    initialized=true;
    Serial.printf("NEXUS ESP-NOW ready (channel %u)\n",unsigned(channel()));
    return true;
}
void update() {
    uint32_t now=millis();
    if(!initialized) {
        if(now-lastInit>=3000) begin();
        return;
    }
    Incoming in;
    for(uint8_t i=0;i<8 && xQueueReceive(queue,&in,0)==pdTRUE;++i) process(in);
    if(state==SendState::Waiting && (attempts==0 || now-lastAttempt>=800)) {
        if(attempts>=4) { state=SendState::Failed; return; }
        transmit(outgoing); ++attempts; lastAttempt=now;
    }
}
uint8_t channel() {
    uint8_t primary=0; wifi_second_chan_t second;
    esp_wifi_get_channel(&primary,&second);
    return primary;
}
bool ready() { return initialized; }
bool send(const String& text) {
    if(!initialized || state==SendState::Waiting || !text.length() || text.length()>MAX_MESSAGE) return false;
    for(size_t i=0;i<text.length();++i) if(!supported(text[i])) return false;
    outgoing={}; outgoing.type=DATA; outgoing.session=session; outgoing.id=++sequence;
    memcpy(outgoing.target,broadcast,6);
    outgoing.length=text.length(); memcpy(outgoing.text,text.c_str(),text.length()+1);
    attempts=0; state=SendState::Waiting;
    return true;
}
bool retry() {
    if(!initialized || state!=SendState::Failed) return false;
    attempts=0; state=SendState::Waiting;
    return true;
}
SendState status(){return state;}
uint8_t count(){return used;}
bool message(uint8_t index,Message& out) {
    if(index>=used) return false;
    out=inbox[index]; return true;
}
}
