#pragma once
#include <Arduino.h>

namespace NexusRadio {
constexpr uint8_t OFFLINE_CHANNEL = 6;
constexpr size_t MAX_MESSAGE = 128;
constexpr uint8_t INBOX_CAPACITY = 8;
enum class SendState { Idle, Waiting, Delivered, Failed };
struct Message {
    uint32_t session;
    uint32_t id;
    uint8_t sender[6];
    char text[MAX_MESSAGE + 1];
};
bool begin();
void update();
uint8_t channel();
bool ready();
bool send(const String& text);
bool retry();
SendState status();
uint8_t count();
bool message(uint8_t newestIndex, Message& out);
}
