#include "../NexusComms/src/protocol.h"
#include <cassert>
#include <cstdio>
using namespace NexusProtocol;
int main() {
    Packet p{};
    p.type=DATA; p.session=0x12345678; p.id=0x90abcdef;
    memset(p.target,255,6); memcpy(p.text,"HELLO 123?",10); p.length=10;
    uint8_t data[HEADER+MAX_TEXT]{};
    auto len=encode(p,data);
    assert(len==HEADER+10); Packet q{};
    assert(decode(data,len,q)); assert(q.id==p.id && q.session==p.session);
    assert(strcmp(q.text,"HELLO 123?")==0);
    assert(!decode(data,len-1,q)); data[2]=99; assert(!decode(data,len,q)); data[2]=VERSION;
    data[HEADER]=0; assert(!decode(data,len,q)); data[HEADER]='H';
    p.type=ACK; p.length=0; len=encode(p,data); assert(len==HEADER && decode(data,len,q));
    p.type=DATA; p.length=MAX_TEXT; memset(p.text,'A',MAX_TEXT);
    len=encode(p,data); assert(len==HEADER+MAX_TEXT && decode(data,len,q));
    assert(q.text[MAX_TEXT]==0);
    p.length=MAX_TEXT+1; assert(!encode(p,data));
    puts("Protocol: round trip, bounds, corrupt/version rejection and ACK passed.");
}
