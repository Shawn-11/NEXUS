#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>

// Hardware configuration
#define OLED_CLK 18
#define OLED_DATA 23
#define OLED_RES 16
#define OLED_DC 17
#define OLED_CS 21

#define BTN_UP 25
#define BTN_SELECT 26
#define BTN_DOWN 27

U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display(
    U8G2_R0,
    OLED_CLK,
    OLED_DATA,
    OLED_CS,
    OLED_DC,
    OLED_RES
);

// Centre text horizontally
void drawCentered(const char* text, int y) {
    int x = (128 - display.getStrWidth(text)) / 2;
    display.drawStr(x, y, text);
}

// Startup animation
void bootAnimation() {
    const char* logo = "NEXUS";

    display.setFont(u8g2_font_helvB18_tr);

    int logoX = (128 - display.getStrWidth(logo)) / 2;

    // Progressive logo reveal
    for (int i = 0; i <= 5; i++) {
        display.clearBuffer();

        char visible[6] = {};
        memcpy(visible, logo, i);

        display.drawStr(logoX, 33, visible);
        display.sendBuffer();

        delay(120);
    }

    delay(300);

    // Loading sequence
    for (int progress = 0; progress <= 100; progress += 2) {
        display.clearBuffer();

        display.setFont(u8g2_font_helvB18_tr);
        drawCentered("NEXUS", 26);

        display.setFont(u8g2_font_5x7_tr);

        if (progress < 25)
            drawCentered("INITIALISING CORE", 39);
        else if (progress < 50)
            drawCentered("CONFIGURING DISPLAY", 39);
        else if (progress < 75)
            drawCentered("CONFIGURING INPUT", 39);
        else
            drawCentered("STARTING INTERFACE", 39);

        display.drawFrame(9, 46, 110, 7);
        display.drawBox(11, 48, progress * 106 / 100, 3);

        char percentage[8];
        snprintf(percentage, sizeof(percentage), "%d%%", progress);

        drawCentered(percentage, 63);

        display.sendBuffer();
        delay(30);
    }

    delay(200);
}

// ========================================
// NEXUS V0.3 - Interface Engine
// ========================================

enum ButtonEvent {
    NONE,
    SHORT_PRESS,
    LONG_PRESS
};

class Button {
private:
    uint8_t pin;
    bool stableState = HIGH;
    bool lastReading = HIGH;
    bool longTriggered = false;

    unsigned long lastChange = 0;
    unsigned long pressedAt = 0;

public:
    Button(uint8_t gpio) : pin(gpio) {}

    void begin() {
        pinMode(pin, INPUT_PULLUP);
    }

    ButtonEvent update() {
        unsigned long now = millis();
        bool reading = digitalRead(pin);

        if (reading != lastReading) {
            lastChange = now;
            lastReading = reading;
        }

        if (now - lastChange >= 25) {
            if (reading != stableState) {
                stableState = reading;

                if (stableState == LOW) {
                    pressedAt = now;
                    longTriggered = false;
                } else if (!longTriggered) {
                    return SHORT_PRESS;
                }
            }
        }

        if (stableState == LOW &&
            !longTriggered &&
            now - pressedAt >= 700) {

            longTriggered = true;
            return LONG_PRESS;
        }

        return NONE;
    }
};

Button upButton(BTN_UP);
Button selectButton(BTN_SELECT);
Button downButton(BTN_DOWN);

// ========================================
// Menu configuration
// ========================================

const char* menuItems[] = {
    "Dashboard",
    "Clock",
    "Stopwatch",
    "Focus Timer",
    "System Monitor",
    "Settings"
};

const int MENU_COUNT =
    sizeof(menuItems) / sizeof(menuItems[0]);

const int VISIBLE_ITEMS = 4;

int selectedItem = 0;
int scrollOffset = 0;
int activeApp = -1;

bool needsRedraw = true;

// ========================================
// Menu renderer
// ========================================

void drawMenu() {
    display.clearBuffer();

    // Header
    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(2, 9, "NEXUS");

    char counter[10];

    snprintf(
        counter,
        sizeof(counter),
        "%d/%d",
        selectedItem + 1,
        MENU_COUNT
    );

    display.drawStr(
        126 - display.getStrWidth(counter),
        9,
        counter
    );

    display.drawHLine(0, 12, 128);

    // Menu items
    for (int i = 0; i < VISIBLE_ITEMS; i++) {

        int index = scrollOffset + i;

        if (index >= MENU_COUNT)
            break;

        int y = 14 + i * 10;

        if (index == selectedItem) {
            display.setDrawColor(1);
            display.drawBox(0, y, 123, 10);

            display.setDrawColor(0);
            display.drawStr(3, y + 8, ">");
            display.drawStr(14, y + 8, menuItems[index]);

            display.setDrawColor(1);
        } else {
            display.drawStr(14, y + 8, menuItems[index]);
        }
    }

    // Scrollbar
    int trackHeight = 40;

    int thumbHeight =
        trackHeight * VISIBLE_ITEMS / MENU_COUNT;

    int thumbPosition =
        scrollOffset * (trackHeight - thumbHeight)
        / (MENU_COUNT - VISIBLE_ITEMS);

    display.drawVLine(126, 14, trackHeight);

    display.drawBox(
        125,
        14 + thumbPosition,
        3,
        thumbHeight
    );

    // Footer
    display.drawHLine(0, 55, 128);

    display.setFont(u8g2_font_5x7_tr);

    display.drawStr(2, 63, "UP");
    drawCentered("SELECT", 63);
    display.drawStr(106, 63, "DOWN");

    display.sendBuffer();
}

// ========================================
// Application renderer
// ========================================

void drawApplication() {
    display.clearBuffer();

    display.setFont(u8g2_font_6x10_tr);
    drawCentered(menuItems[activeApp], 10);

    display.drawHLine(0, 14, 128);

    display.setFont(u8g2_font_helvB10_tr);
    drawCentered("Coming Soon", 35);

    display.setFont(u8g2_font_5x7_tr);
    drawCentered("Under Development", 46);

    display.drawHLine(0, 54, 128);
    drawCentered("Hold SELECT to return", 63);

    display.sendBuffer();
}

// ========================================
// Navigation controller
// ========================================

void updateScroll() {
    if (selectedItem < scrollOffset) {
        scrollOffset = selectedItem;
    }

    if (selectedItem >= scrollOffset + VISIBLE_ITEMS) {
        scrollOffset =
            selectedItem - VISIBLE_ITEMS + 1;
    }
}

void handleNavigation() {
    ButtonEvent up = upButton.update();
    ButtonEvent select = selectButton.update();
    ButtonEvent down = downButton.update();

    // Main menu
    if (activeApp == -1) {

        if (up == SHORT_PRESS) {
            selectedItem =
                (selectedItem - 1 + MENU_COUNT)
                % MENU_COUNT;

            updateScroll();
            needsRedraw = true;
        }

        if (down == SHORT_PRESS) {
            selectedItem =
                (selectedItem + 1) % MENU_COUNT;

            updateScroll();
            needsRedraw = true;
        }

        if (select == SHORT_PRESS) {
            activeApp = selectedItem;
            needsRedraw = true;
        }
    }

    // Inside application
    else {
        if (select == LONG_PRESS) {
            activeApp = -1;
            needsRedraw = true;
        }
    }
}

// ========================================
// Main system
// ========================================

void setup() {
    Serial.begin(115200);

    upButton.begin();
    selectButton.begin();
    downButton.begin();

    display.begin();

    bootAnimation();

    needsRedraw = true;
}

void loop() {
    handleNavigation();

    if (needsRedraw) {
        needsRedraw = false;

        if (activeApp == -1) {
            drawMenu();
        } else {
            drawApplication();
        }
    }
}