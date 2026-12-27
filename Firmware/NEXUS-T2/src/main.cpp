
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// NEXUS T2 hardware configuration
constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;

constexpr int MORSE_PIN = 25;
constexpr int DELETE_PIN = 26;
constexpr int SEND_PIN = 27;

constexpr int BUZZER_PIN = 33; // Reserved
constexpr int DEBOUNCE_MS = 25;

LiquidCrystal_I2C* lcd = nullptr;

struct Button {
    uint8_t pin;
    const char* name;
    bool raw;
    bool stable;
    unsigned long changed;
    unsigned long pressed;

    Button(uint8_t p, const char* n)
        : pin(p),
          name(n),
          raw(HIGH),
          stable(HIGH),
          changed(0),
          pressed(0) {}
};

Button buttons[] = {
    {MORSE_PIN, "MORSE"},
    {DELETE_PIN, "DELETE"},
    {SEND_PIN, "SEND"}
};

void showLCD(const char* line1, const char* line2) {
    if (!lcd) return;

    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print(line1);
    lcd->setCursor(0, 1);
    lcd->print(line2);
}

uint8_t scanLCD() {
    uint8_t found = 0;

    Serial.println("Scanning I2C bus...");

    for (uint8_t address = 1; address < 127; address++) {
        Wire.beginTransmission(address);

        if (Wire.endTransmission() == 0) {
            Serial.printf("I2C device: 0x%02X\n", address);

            if (found == 0)
                found = address;
        }
    }

    return found;
}

void updateButton(Button& b) {
    bool reading = digitalRead(b.pin);
    unsigned long now = millis();

    if (reading != b.raw) {
        b.raw = reading;
        b.changed = now;
    }

    if (now - b.changed < DEBOUNCE_MS)
        return;

    if (b.stable == b.raw)
        return;

    b.stable = b.raw;

    if (b.stable == LOW) {
        b.pressed = now;

        Serial.printf("%s PRESSED\n", b.name);
        showLCD(b.name, "Pressed...");
    } else {
        unsigned long duration = now - b.pressed;

        Serial.printf(
            "%s RELEASED: %lu ms\n",
            b.name,
            duration
        );

        char line[17];

        if (b.pin == MORSE_PIN) {
            snprintf(
                line,
                sizeof(line),
                "%s %lu ms",
                duration < 300 ? "DOT" : "DASH",
                duration
            );
        } else {
            snprintf(
                line,
                sizeof(line),
                "%lu ms",
                duration
            );
        }

        showLCD(b.name, line);
    }
}

void setup() {
    Serial.begin(115200);

    Serial.println();
    Serial.println("====================");
    Serial.println("NEXUS T2 DIAGNOSTICS");
    Serial.println("====================");

    for (auto& b : buttons) {
        pinMode(b.pin, INPUT_PULLUP);
    }

    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);

    uint8_t address = scanLCD();

    if (address != 0) {
        lcd = new LiquidCrystal_I2C(address, 16, 2);

        lcd->init();
        lcd->backlight();

        showLCD("NEXUS T2", "Hardware Test");

        Serial.println("LCD initialised");
    } else {
        Serial.println("ERROR: LCD not detected");
    }

    Serial.println("Button test ready");
}

void loop() {
    for (auto& b : buttons) {
        updateButton(b);
    }

    delay(1);
}

