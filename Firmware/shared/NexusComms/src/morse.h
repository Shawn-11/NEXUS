#pragma once

#include <Arduino.h>

namespace Morse {

    const char* encodeChar(char character);

    char decodeChar(const String& code);

    String encode(const String& text);

    String decode(const String& code);

    bool isValid(const String& code);

}