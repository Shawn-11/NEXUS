#include "drivers/display.h"
#include "config.h"

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(
    LCD_ADDRESS,
    LCD_COLS,
    LCD_ROWS
);

static String previousLines[LCD_ROWS];

void beginDisplay() {
    Wire.begin(PIN_SDA, PIN_SCL);

    lcd.init();
    lcd.backlight();

    clearDisplay();
}

void clearDisplay() {
    lcd.clear();

    for (uint8_t i = 0; i < LCD_ROWS; i++) {
        previousLines[i] = "";
    }
}

void setBacklight(bool enabled) {
    if (enabled) {
        lcd.backlight();
    } else {
        lcd.noBacklight();
    }
}

void displayLine(uint8_t row, const String& text) {
    if (row >= LCD_ROWS) return;

    String line = text.substring(0, LCD_COLS);

    while (line.length() < LCD_COLS) {
        line += ' ';
    }

    if (line == previousLines[row]) return;

    lcd.setCursor(0, row);
    lcd.print(line);

    previousLines[row] = line;
}

void displayScreen(const String& top, const String& bottom) {
    displayLine(0, top);
    displayLine(1, bottom);
}