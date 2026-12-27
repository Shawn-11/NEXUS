#pragma once

#include <Arduino.h>

class MorseInput {

public:

    static constexpr uint32_t DASH_MS = 300;
    static constexpr uint32_t LETTER_GAP_MS = 600;
    static constexpr uint32_t WORD_GAP_MS = 1200;

    static constexpr size_t MAX_TEXT = 128;
    static constexpr size_t MAX_SYMBOLS = 6;

    void press(uint32_t duration);
    void update(bool keyHeld);

    void commitCharacter();
    void insertSpace();
    void backspace();
    void clear();

    const String& getText() const;
    const String& getSymbols() const;

private:

    String text;
    String symbols;

    uint32_t lastInput = 0;

    bool pendingSpace = false;
};