#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>
#include <WiFi.h>
#include <time.h>
#include "secrets.h"

// ========================================
// NEXUS V0.6.0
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

#define FIRMWARE_VERSION "V0.6.0"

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
        126 - display.getStrWidth(text), y, text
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

class Button {
private:
    uint8_t pin;

    bool stableState = HIGH;
    bool lastReading = HIGH;
    bool releasedEvent = false;

    unsigned long lastChange = 0;

public:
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

        if (now - lastChange >= 25) {
            if (reading != stableState) {
                stableState = reading;

                if (stableState == HIGH) {
                    releasedEvent = true;
                }
            }
        }
    }

    bool isPressed() {
        return stableState == LOW;
    }

    bool wasReleased() {
        return releasedEvent;
    }
};

Button upButton(BTN_UP);
Button selectButton(BTN_SELECT);
Button downButton(BTN_DOWN);

bool comboLatched = false;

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

        Serial.println(
            connected
            ? "WiFi connected"
            : "WiFi disconnected"
        );
    }

    if (!connected &&
        millis() - lastWiFiRetry >= 30000) {

        lastWiFiRetry = millis();
        WiFi.reconnect();
    }
}

bool readLocalTime(struct tm &timeInfo) {
    time_t now = time(nullptr);

    if (now < 1700000000)
        return false;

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
// Stopwatch engine
// ========================================

bool stopwatchRunning = false;

unsigned long stopwatchStart = 0;
unsigned long stopwatchAccumulated = 0;

unsigned long lastLapTotal = 0;
unsigned long lastLapDuration = 0;

unsigned int lapCount = 0;

unsigned long getStopwatchElapsed() {
    if (stopwatchRunning) {
        return stopwatchAccumulated
             + (millis() - stopwatchStart);
    }

    return stopwatchAccumulated;
}

void toggleStopwatch() {
    if (stopwatchRunning) {
        stopwatchAccumulated =
            getStopwatchElapsed();

        stopwatchRunning = false;
    } else {
        stopwatchStart = millis();
        stopwatchRunning = true;
    }
}

void resetStopwatch() {
    stopwatchRunning = false;
    stopwatchStart = 0;
    stopwatchAccumulated = 0;

    lastLapTotal = 0;
    lastLapDuration = 0;
    lapCount = 0;
}

void recordLap() {
    if (!stopwatchRunning)
        return;

    unsigned long elapsed =
        getStopwatchElapsed();

    lastLapDuration =
        elapsed - lastLapTotal;

    lastLapTotal = elapsed;
    lapCount++;
}

void formatStopwatch(
    unsigned long elapsed,
    char* buffer,
    size_t bufferSize
) {
    snprintf(
        buffer,
        bufferSize,
        "%02lu:%02lu.%02lu",
        elapsed / 60000,
        (elapsed / 1000) % 60,
        (elapsed / 10) % 100
    );
}

// ========================================
// Focus timer engine
// ========================================

enum FocusState {
    FOCUS_READY,
    FOCUS_RUNNING,
    FOCUS_PAUSED,
    FOCUS_COMPLETE
};

FocusState focusState = FOCUS_READY;

int focusMinutes = 25;

unsigned long focusRemaining = 25UL * 60000;
unsigned long focusStartedAt = 0;

unsigned long getFocusRemaining() {
    if (focusState != FOCUS_RUNNING)
        return focusRemaining;

    unsigned long elapsed =
        millis() - focusStartedAt;

    if (elapsed >= focusRemaining)
        return 0;

    return focusRemaining - elapsed;
}

void resetFocus() {
    focusState = FOCUS_READY;
    focusRemaining =
        (unsigned long)focusMinutes * 60000;
}

void toggleFocus() {
    switch (focusState) {

        case FOCUS_READY:
        case FOCUS_PAUSED:

            focusStartedAt = millis();
            focusState = FOCUS_RUNNING;
            break;

        case FOCUS_RUNNING:

            focusRemaining = getFocusRemaining();

            focusState = focusRemaining == 0
                ? FOCUS_COMPLETE
                : FOCUS_PAUSED;

            break;

        case FOCUS_COMPLETE:

            resetFocus();
            break;
    }
}

void adjustFocus(int change) {
    if (focusState != FOCUS_READY)
        return;

    focusMinutes = constrain(
        focusMinutes + change,
        1,
        120
    );

    focusRemaining =
        (unsigned long)focusMinutes * 60000;
}

void updateFocus() {
    if (focusState == FOCUS_RUNNING &&
        getFocusRemaining() == 0) {

        focusRemaining = 0;
        focusState = FOCUS_COMPLETE;

        // Open completion screen automatically
        activeApp = 3;
        selectedItem = 3;
        needsRedraw = true;
    }
}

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

    drawFooter("Any 2 buttons: EXIT");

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

    drawFooter("Any 2 buttons: EXIT");

    display.sendBuffer();
}

// ========================================
// Application 3: Stopwatch
// ========================================

void drawStopwatch() {
    display.clearBuffer();

    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(2, 9, "STOPWATCH");

    display.setFont(u8g2_font_5x7_tr);

    if (stopwatchRunning)
        drawRight("RUNNING", 9);
    else if (getStopwatchElapsed() > 0)
        drawRight("PAUSED", 9);
    else
        drawRight("READY", 9);

    display.drawHLine(0, 12, 128);

    char elapsedText[24];

    formatStopwatch(
        getStopwatchElapsed(),
        elapsedText,
        sizeof(elapsedText)
    );

    display.setFont(u8g2_font_helvB18_tr);

    if (display.getStrWidth(elapsedText) > 128)
        display.setFont(u8g2_font_helvB14_tr);

    drawCentered(elapsedText, 36);

    display.setFont(u8g2_font_5x7_tr);

    char lapText[16];
    char lapTime[24];

    snprintf(
        lapText,
        sizeof(lapText),
        "LAP %02u",
        lapCount
    );

    formatStopwatch(
        lastLapDuration,
        lapTime,
        sizeof(lapTime)
    );

    display.drawStr(2, 49, lapText);
    drawRight(lapTime, 49);

    display.drawHLine(0, 54, 128);

    if (stopwatchRunning) {

        display.drawStr(2, 63, "LAP");
        drawCentered("PAUSE", 63);
        drawRight("---", 63);

    } else {

        display.drawStr(2, 63, "---");

        drawCentered(
            getStopwatchElapsed() > 0
            ? "RESUME"
            : "START",
            63
        );

        drawRight("RESET", 63);
    }

    display.sendBuffer();
}

// ========================================
// Application 4: Focus timer
// ========================================

void drawFocusTimer() {
    display.clearBuffer();

    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(2, 9, "FOCUS");

    display.setFont(u8g2_font_5x7_tr);

    switch (focusState) {
        case FOCUS_READY:
            drawRight("READY", 9);
            break;

        case FOCUS_RUNNING:
            drawRight("RUNNING", 9);
            break;

        case FOCUS_PAUSED:
            drawRight("PAUSED", 9);
            break;

        case FOCUS_COMPLETE:
            drawRight("DONE", 9);
            break;
    }

    display.drawHLine(0, 12, 128);

    // Completion notification
    if (focusState == FOCUS_COMPLETE) {

        if ((millis() / 500) % 2 == 0) {
            display.drawBox(0, 16, 128, 34);
            display.setDrawColor(0);
        }

        display.setFont(u8g2_font_helvB14_tr);
        drawCentered("COMPLETE!", 37);

        display.setDrawColor(1);

        drawFooter("SELECT to dismiss");

        display.sendBuffer();
        return;
    }

    unsigned long remaining =
        getFocusRemaining();

    unsigned long seconds =
        (remaining + 999) / 1000;

    char timerText[16];

    snprintf(
        timerText,
        sizeof(timerText),
        "%02lu:%02lu",
        seconds / 60,
        seconds % 60
    );

    display.setFont(u8g2_font_helvB18_tr);
    drawCentered(timerText, 36);

    // Progress bar
    unsigned long total =
        (unsigned long)focusMinutes * 60000;

    int progress =
        (total - remaining) * 100 / total;

    display.drawFrame(9, 43, 110, 8);

    display.drawBox(
        11,
        45,
        progress * 106 / 100,
        4
    );

    display.drawHLine(0, 54, 128);

    display.setFont(u8g2_font_5x7_tr);

    switch (focusState) {

        case FOCUS_READY:

            display.drawStr(2, 63, "+1 MIN");
            drawCentered("START", 63);
            drawRight("-1 MIN", 63);
            break;

        case FOCUS_RUNNING:

            display.drawStr(2, 63, "---");
            drawCentered("PAUSE", 63);
            drawRight("---", 63);
            break;

        case FOCUS_PAUSED:

            display.drawStr(2, 63, "---");
            drawCentered("RESUME", 63);
            drawRight("RESET", 63);
            break;

        default:
            break;
    }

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

    drawFooter("Any 2 buttons: EXIT");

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

        case 2:
            drawStopwatch();
            break;

        case 3:
            drawFocusTimer();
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
    upButton.update();
    selectButton.update();
    downButton.update();

    int pressedCount =
        upButton.isPressed()
        + selectButton.isPressed()
        + downButton.isPressed();

    // Global two-button exit gesture
    if (pressedCount >= 2) {

        if (!comboLatched) {
            comboLatched = true;

            if (activeApp != -1) {
                activeApp = -1;
                updateScroll();
                needsRedraw = true;
            }
        }

        return;
    }

    // Suppress individual actions until
    // every button has been released
    if (comboLatched) {

        if (pressedCount == 0) {
            comboLatched = false;
        }

        return;
    }

    bool up = upButton.wasReleased();
    bool select = selectButton.wasReleased();
    bool down = downButton.wasReleased();

    // Main menu
    if (activeApp == -1) {

        if (up) {
            selectedItem =
                (selectedItem - 1 + MENU_COUNT)
                % MENU_COUNT;

            updateScroll();
            needsRedraw = true;
        }

        if (down) {
            selectedItem =
                (selectedItem + 1) % MENU_COUNT;

            updateScroll();
            needsRedraw = true;
        }

        if (select) {
            activeApp = selectedItem;
            needsRedraw = true;
        }

        return;
    }

    // Stopwatch controls
    if (activeApp == 2) {

        if (select) {
            toggleStopwatch();
            needsRedraw = true;
        }

        if (up && stopwatchRunning) {
            recordLap();
            needsRedraw = true;
        }

        if (down && !stopwatchRunning) {
            resetStopwatch();
            needsRedraw = true;
        }
    }

    // Focus timer controls
    if (activeApp == 3) {

        if (select) {
            toggleFocus();
            needsRedraw = true;
        }

        if (up && focusState == FOCUS_READY) {
            adjustFocus(1);
            needsRedraw = true;
        }

        if (down) {

            if (focusState == FOCUS_READY) {
                adjustFocus(-1);
                needsRedraw = true;
            }

            else if (focusState == FOCUS_PAUSED) {
                resetFocus();
                needsRedraw = true;
            }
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

    Serial.println("NEXUS V0.6.0 ONLINE");
}

void loop() {
    updateWiFi();
    updateFocus();
    handleNavigation();

    unsigned long now = millis();

    // Dashboard and clock refresh
    if (activeApp == 0 || activeApp == 1) {

        if (now - lastRefresh >= 1000) {
            lastRefresh = now;
            needsRedraw = true;
        }
    }

    // Stopwatch refresh
    if (activeApp == 2 && stopwatchRunning) {

        if (now - lastRefresh >= 40) {
            lastRefresh = now;
            needsRedraw = true;
        }
    }

    // Focus timer refresh
    if (activeApp == 3 &&
        (focusState == FOCUS_RUNNING ||
         focusState == FOCUS_COMPLETE)) {

        if (now - lastRefresh >= 100) {
            lastRefresh = now;
            needsRedraw = true;
        }
    }

    if (needsRedraw) {

        needsRedraw = false;

        if (activeApp == -1)
            drawMenu();
        else
            drawApplication();
    }

    delay(1);
}