#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>
#include <WiFi.h>
#include <time.h>
#include "secrets.h"

// ========================================
// NEXUS V0.4.0
// Hardware configuration
// ========================================

#define OLED_CLK 18
#define OLED_DATA 23
#define OLED_RES 16
#define OLED_DC 17
#define OLED_CS 21

#define BTN_UP 25
#define BTN_SELECT 26
#define BTN_DOWN 27

#define FIRMWARE_VERSION "V0.4.0"

U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display(
    U8G2_R0,
    OLED_CLK,
    OLED_DATA,
    OLED_CS,
    OLED_DC,
    OLED_RES
);

// ========================================
// Display utilities
// ========================================

void drawCentered(const char* text, int y) {
    int x = (128 - display.getStrWidth(text)) / 2;
    display.drawStr(x, y, text);
}

void drawRight(const char* text, int y) {
    display.drawStr(
        126 - display.getStrWidth(text),
        y,
        text
    );
}

void drawHeader(const char* title) {
    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(2, 9, title);

    display.setFont(u8g2_font_5x7_tr);

    drawRight(
        WiFi.status() == WL_CONNECTED ? "WiFi" : "OFF",
        9
    );

    display.drawHLine(0, 12, 128);
}

void drawFooter(const char* text) {
    display.drawHLine(0, 54, 128);
    display.setFont(u8g2_font_5x7_tr);
    drawCentered(text, 63);
}

// ========================================
// Boot animation
// ========================================

void bootAnimation() {
    const char* logo = "NEXUS";

    display.setFont(u8g2_font_helvB18_tr);

    int logoX =
        (128 - display.getStrWidth(logo)) / 2;

    for (int i = 0; i <= 5; i++) {
        display.clearBuffer();

        char visible[6] = {};
        memcpy(visible, logo, i);

        display.drawStr(logoX, 33, visible);
        display.sendBuffer();

        delay(120);
    }

    delay(300);

    for (int progress = 0;
         progress <= 100;
         progress += 2) {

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

        display.drawBox(
            11, 48,
            progress * 106 / 100,
            3
        );

        char percentage[8];

        snprintf(
            percentage,
            sizeof(percentage),
            "%d%%",
            progress
        );

        drawCentered(percentage, 63);

        display.sendBuffer();
        delay(30);
    }

    delay(200);
}

// ========================================
// Button engine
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
// Wi-Fi and time service
// ========================================

const long GMT_OFFSET = 8 * 3600;
const int DAYLIGHT_OFFSET = 0;

unsigned long lastWiFiRetry = 0;

bool previousWiFiState = false;

void startWiFi() {
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    lastWiFiRetry = millis();

    configTime(
        GMT_OFFSET,
        DAYLIGHT_OFFSET,
        "pool.ntp.org",
        "time.google.com"
    );
}

void updateWiFi() {
    bool connected =
        WiFi.status() == WL_CONNECTED;

    if (connected != previousWiFiState) {
        previousWiFiState = connected;

        if (connected) {
            Serial.println("WiFi connected");
        } else {
            Serial.println("WiFi disconnected");
        }
    }

    if (!connected &&
        millis() - lastWiFiRetry >= 30000) {

        lastWiFiRetry = millis();
        WiFi.reconnect();
    }
}

bool readLocalTime(struct tm &timeInfo) {
    time_t now = time(nullptr);

    if (now < 1700000000) {
        return false;
    }

    return localtime_r(&now, &timeInfo) != nullptr;
}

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

unsigned long lastRefresh = 0;

// ========================================
// Menu renderer
// ========================================

void drawMenu() {
    display.clearBuffer();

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

    drawRight(counter, 9);

    display.drawHLine(0, 12, 128);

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
            display.drawStr(
                14, y + 8, menuItems[index]
            );

            display.setDrawColor(1);
        } else {
            display.drawStr(
                14, y + 8, menuItems[index]
            );
        }
    }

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

    display.drawHLine(0, 55, 128);

    display.setFont(u8g2_font_5x7_tr);
    display.drawStr(2, 63, "UP");
    drawCentered("SELECT", 63);
    display.drawStr(106, 63, "DOWN");

    display.sendBuffer();
}

// ========================================
// Application 1: Dashboard
// ========================================

void drawDashboard() {
    display.clearBuffer();
    drawHeader("DASHBOARD");

    struct tm timeInfo;

    char clockText[16] = "--:--";

    if (readLocalTime(timeInfo)) {
        strftime(
            clockText,
            sizeof(clockText),
            "%H:%M",
            &timeInfo
        );
    }

    display.setFont(u8g2_font_helvB18_tr);
    drawCentered(clockText, 34);

    display.setFont(u8g2_font_5x7_tr);

    unsigned long uptime = millis() / 1000;

    char uptimeText[24];

    snprintf(
        uptimeText,
        sizeof(uptimeText),
        "UP: %02lu:%02lu:%02lu",
        uptime / 3600,
        (uptime / 60) % 60,
        uptime % 60
    );

    display.drawStr(2, 43, uptimeText);

    char memoryText[24];

    snprintf(
        memoryText,
        sizeof(memoryText),
        "FREE HEAP: %lu KB",
        (unsigned long)(ESP.getFreeHeap() / 1024)
    );

    display.drawStr(2, 51, memoryText);

    drawFooter("Hold SELECT to return");

    display.sendBuffer();
}

// ========================================
// Application 2: Clock
// ========================================

void drawClock() {
    display.clearBuffer();
    drawHeader("CLOCK");

    struct tm timeInfo;

    if (readLocalTime(timeInfo)) {

        char clockText[16];
        char dateText[24];
        char dayText[16];

        strftime(
            clockText,
            sizeof(clockText),
            "%H:%M:%S",
            &timeInfo
        );

        strftime(
            dateText,
            sizeof(dateText),
            "%d %b %Y",
            &timeInfo
        );

        strftime(
            dayText,
            sizeof(dayText),
            "%A",
            &timeInfo
        );

        display.setFont(u8g2_font_helvB18_tr);
        drawCentered(clockText, 33);

        display.setFont(u8g2_font_6x10_tr);
        drawCentered(dateText, 44);

        display.setFont(u8g2_font_5x7_tr);
        drawCentered(dayText, 52);

    } else {
        display.setFont(u8g2_font_6x10_tr);
        drawCentered("Synchronising...", 32);

        display.setFont(u8g2_font_5x7_tr);
        drawCentered("Waiting for network time", 44);
    }

    drawFooter("Hold SELECT to return");

    display.sendBuffer();
}

// ========================================
// Placeholder applications
// ========================================

void drawPlaceholder() {
    display.clearBuffer();

    drawHeader(menuItems[activeApp]);

    display.setFont(u8g2_font_helvB10_tr);
    drawCentered("Coming Soon", 35);

    display.setFont(u8g2_font_5x7_tr);
    drawCentered("Under Development", 46);

    drawFooter("Hold SELECT to return");

    display.sendBuffer();
}

void drawApplication() {
    switch (activeApp) {
        case 0:
            drawDashboard();
            break;

        case 1:
            drawClock();
            break;

        default:
            drawPlaceholder();
            break;
    }
}

// ========================================
// Navigation controller
// ========================================

void updateScroll() {
    if (selectedItem < scrollOffset) {
        scrollOffset = selectedItem;
    }

    if (selectedItem >=
        scrollOffset + VISIBLE_ITEMS) {

        scrollOffset =
            selectedItem - VISIBLE_ITEMS + 1;
    }
}

void handleNavigation() {
    ButtonEvent up = upButton.update();
    ButtonEvent select = selectButton.update();
    ButtonEvent down = downButton.update();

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

    } else {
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

    startWiFi();
    bootAnimation();

    needsRedraw = true;

    Serial.println("NEXUS V0.4.0 ONLINE");
}

void loop() {
    updateWiFi();
    handleNavigation();

    unsigned long now = millis();

    if (activeApp == 0 || activeApp == 1) {
        if (now - lastRefresh >= 1000) {
            lastRefresh = now;
            needsRedraw = true;
        }
    }

    if (needsRedraw) {
        needsRedraw = false;

        if (activeApp == -1) {
            drawMenu();
        } else {
            drawApplication();
        }
    }
}