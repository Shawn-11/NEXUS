#pragma once
#include <Arduino.h>
namespace NexusUi {
enum class App { Receive, Send, Translate };
struct Input {
    bool up, select, down, held;
    uint32_t upMs, selectMs, downMs;
};
struct Screen {
    String title, content, help;
};
void open(App app);
Screen update(const Input& input);
}
