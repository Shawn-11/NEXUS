#include "morse_input.h"
#include "morse.h"

void MorseInput::press(uint32_t duration) {

    if (symbols.length() >= MAX_SYMBOLS)
        return;

    if (pendingSpace) {
        insertSpace();
        pendingSpace = false;
    }

    symbols += duration >= DASH_MS
        ? '-'
        : '.';

    lastInput = millis();
}

void MorseInput::update(bool keyHeld) {

    if (keyHeld)
        return;

    uint32_t elapsed = millis() - lastInput;

    if (symbols.length() > 0 &&
        elapsed >= LETTER_GAP_MS) {

        commitCharacter();
    }

    if (symbols.length() == 0 &&
        text.length() > 0 &&
        elapsed >= WORD_GAP_MS) {

        pendingSpace = true;
    }
}

void MorseInput::commitCharacter() {

    if (symbols.length() == 0)
        return;

    if (text.length() < MAX_TEXT) {

        text += Morse::decodeChar(symbols);
    }

    symbols = "";
}

void MorseInput::insertSpace() {

    if (text.length() > 0 &&
        text.length() < MAX_TEXT &&
        !text.endsWith(" ")) {

        text += ' ';
    }

    pendingSpace = false;
    lastInput = millis();
}

void MorseInput::backspace() {

    pendingSpace = false;
    lastInput = millis();

    if (symbols.length() > 0) {

        symbols.remove(symbols.length() - 1);

    } else if (text.length() > 0) {

        text.remove(text.length() - 1);
    }
}

void MorseInput::clear() {

    text = "";
    symbols = "";

    pendingSpace = false;
    lastInput = millis();
}

const String& MorseInput::getText() const {
    return text;
}

const String& MorseInput::getSymbols() const {
    return symbols;
}