#include "morse.h"

namespace {

struct MorseEntry {
    char character;
    const char* code;
};

constexpr MorseEntry TABLE[] = {

    {'A', ".-"},
    {'B', "-..."},
    {'C', "-.-."},
    {'D', "-.."},
    {'E', "."},
    {'F', "..-."},
    {'G', "--."},
    {'H', "...."},
    {'I', ".."},
    {'J', ".---"},
    {'K', "-.-"},
    {'L', ".-.."},
    {'M', "--"},
    {'N', "-."},
    {'O', "---"},
    {'P', ".--."},
    {'Q', "--.-"},
    {'R', ".-."},
    {'S', "..."},
    {'T', "-"},
    {'U', "..-"},
    {'V', "...-"},
    {'W', ".--"},
    {'X', "-..-"},
    {'Y', "-.--"},
    {'Z', "--.."},

    {'0', "-----"},
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."},

    {'.', ".-.-.-"},
    {',', "--..--"},
    {'?', "..--.."},
    {'!', "-.-.--"},
    {'/', "-..-."},
    {'-', "-....-"},
    {'@', ".--.-."}
};

}

namespace Morse {

const char* encodeChar(char character) {

    character = toupper(
        static_cast<unsigned char>(character)
    );

    for (const auto& entry : TABLE) {

        if (entry.character == character)
            return entry.code;
    }

    return nullptr;
}

char decodeChar(const String& code) {

    for (const auto& entry : TABLE) {

        if (code == entry.code)
            return entry.character;
    }

    return '?';
}

bool isValid(const String& code) {

    for (const auto& entry : TABLE) {

        if (code == entry.code)
            return true;
    }

    return false;
}

String encode(const String& text) {

    String result;

    for (unsigned int i = 0; i < text.length(); i++) {

        char character = text[i];

        if (character == ' ') {

            if (result.length() > 0 &&
                !result.endsWith("/ ")) {

                result += "/ ";
            }

            continue;
        }

        const char* code = encodeChar(character);

        if (code != nullptr) {

            result += code;
            result += ' ';
        }
    }

    result.trim();

    return result;
}

String decode(const String& code) {

    String result;
    String token;

    for (unsigned int i = 0; i <= code.length(); i++) {

        char character =
            i < code.length() ? code[i] : ' ';

        if (character == ' ' ||
            character == '/') {

            if (token.length() > 0) {

                result += decodeChar(token);
                token = "";
            }

            if (character == '/' &&
                !result.endsWith(" ")) {

                result += ' ';
            }

        } else {

            token += character;
        }
    }

    result.trim();

    return result;
}

}