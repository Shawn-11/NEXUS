#include "drivers/buttons.h"
#include "config.h"

namespace {
class Button {
private:
    uint8_t pin;

    bool stableState = HIGH;
    bool lastReading = HIGH;

    bool releasedEvent = false;
    bool repeated = false;

    unsigned long lastChange = 0;
    unsigned long pressedAt = 0;
    unsigned long releaseDuration = 0;
    unsigned long lastRepeat = 0;

public:

    unsigned long getDuration() const {
        return releaseDuration;
    }

    Button(uint8_t gpio) : pin(gpio) {}

    void begin() {
        pinMode(pin, INPUT_PULLUP);
    }

    void update() {
        bool reading = digitalRead(pin);
        unsigned long now = millis();

        releasedEvent = false;

        if (reading != lastReading) {
            lastChange = now;
            lastReading = reading;
        }

        if (now - lastChange >= Config::DEBOUNCE_MS &&
            reading != stableState) {

            stableState = reading;

            if (stableState == LOW) {
                pressedAt = now;
                lastRepeat = now;
                repeated = false;
            } else {
                releasedEvent = !repeated;
                releaseDuration = now - pressedAt;
            }
        }
    }

    bool isPressed() {
        return stableState == LOW;
    }

    bool wasReleased() {
        return releasedEvent;
    }

    bool autoRepeat() {
        if (!isPressed())
            return false;

        unsigned long now = millis();
        unsigned long held = now - pressedAt;

        if (held < Config::REPEAT_START_MS)
            return false;

        unsigned long interval = 150;

        if (held >= 4000)
            interval = 40;
        else if (held >= 2000)
            interval = 75;

        if (!repeated ||
            now - lastRepeat >= interval) {

            repeated = true;
            lastRepeat = now;
            return true;
        }

        return false;
    }
};

Button upButton(Config::BTN_UP);
Button selectButton(Config::BTN_SELECT);
Button downButton(Config::BTN_DOWN);
bool comboLatched = false;
}

void beginButtons() {
    upButton.begin();
    selectButton.begin();
    downButton.begin();
}

InputEvents pollButtons() {
    upButton.update();
    selectButton.update();
    downButton.update();

    const int pressedCount = upButton.isPressed() +
        selectButton.isPressed() + downButton.isPressed();
    InputEvents event;

    if (pressedCount >= 2) {
        if (!comboLatched) {
            comboLatched = true;
            event.back = true;
        }
        return event;
    }

    if (comboLatched) {
        if (pressedCount == 0)
            comboLatched = false;
        return event;
    }

    event.up = upButton.wasReleased();
    event.select = selectButton.wasReleased();
    event.down = downButton.wasReleased();
    if (event.up)
        event.upDuration = upButton.getDuration();
    if (event.select)
        event.selectDuration = selectButton.getDuration();
    if (event.down)
        event.downDuration = downButton.getDuration();
    return event;
}

bool upAutoRepeat() { return !comboLatched && upButton.autoRepeat(); }
bool downAutoRepeat() { return !comboLatched && downButton.autoRepeat(); }
bool isSelectHeld() {
    return selectButton.isPressed() || digitalRead(Config::BTN_SELECT) == LOW;
}