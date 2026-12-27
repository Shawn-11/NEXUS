#include "apps/apps.h"
#include "drivers/display.h"
#include "drivers/buttons.h"

#include <morse.h>
#include <morse_input.h>

namespace {

MorseInput translator;

String visibleText(const String& text, size_t width) {

    if (text.length() <= width)
        return text;

    return text.substring(text.length() - width);
}

}

void appMorse(const InputEvents& input) {

    if (input.select) {

        translator.press(input.selectDuration);
    }

    if (input.up) {

        if (input.upDuration >= 500) {

            translator.commitCharacter();
            translator.insertSpace();

        } else {

            translator.commitCharacter();
        }
    }

    if (input.down) {

        translator.backspace();
    }

    translator.update(isSelectHeld());

    String top = "T:";

    top += visibleText(
        translator.getText(),
        14
    );

    String bottom = "M:";

    bottom += translator.getSymbols();

    displayScreen(top, bottom);
}