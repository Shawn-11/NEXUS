#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace NexusProtocol {
constexpr uint8_t VERSION = 1;
constexpr uint8_t DATA = 1, ACK = 2;
constexpr size_t MAX_TEXT = 128, HEADER = 19;
struct Packet {
    uint8_t type;
    uint32_t session, id;
    uint8_t target[6];
    uint8_t length;
    char text[MAX_TEXT + 1];
};
inline void put32(uint8_t* p, uint32_t n) {
    for (int i=0;i<4;++i) p[i]=uint8_t(n >> (8*i));
}
inline uint32_t get32(const uint8_t* p) {
    uint32_t n=0; for(int i=0;i<4;++i) n |= uint32_t(p[i]) << (8*i); return n;
}
inline bool supported(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
        (c != 0 && strchr(" .,?!/-@", c) != nullptr);
}
inline size_t encode(const Packet& p, uint8_t* output) {
    if (p.length > MAX_TEXT || (p.type != DATA && p.type != ACK) ||
        (p.type == DATA ? !p.length : p.length != 0)) return 0;
    for(size_t i=0;i<p.length;++i) if(!supported(p.text[i])) return 0;
    output[0]='N'; output[1]='X'; output[2]=VERSION; output[3]=p.type;
    put32(output+4,p.session); put32(output+8,p.id);
    memcpy(output+12,p.target,6); output[18]=p.length;
    memcpy(output+HEADER,p.text,p.length);
    return HEADER+p.length;
}
inline bool decode(const uint8_t* input, size_t size, Packet& out) {
    if(size<HEADER || input[0]!='N' || input[1]!='X' || input[2]!=VERSION) return false;
    uint8_t type=input[3], length=input[18];
    if(length>MAX_TEXT || size!=HEADER+length ||
       (type!=DATA && type!=ACK) || (type==DATA ? !length : length!=0)) return false;
    for(size_t i=0;i<length;++i) if(!supported(char(input[HEADER+i]))) return false;
    out.type=type; out.session=get32(input+4); out.id=get32(input+8);
    memcpy(out.target,input+12,6); out.length=length;
    memcpy(out.text,input+HEADER,length); out.text[length]=0;
    return true;
}
}
