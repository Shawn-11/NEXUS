#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <time.h>
#include "secrets.h"

// ========================================
// NEXUS V0.8.0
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

#define FIRMWARE_VERSION "V0.8.0"

U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display(
    U8G2_R0,
    OLED_CLK,
    OLED_DATA,
    OLED_CS,
    OLED_DC,
    OLED_RES
);

Preferences preferences;

// ========================================
// Global settings
// ========================================

int brightness = 180;
bool wifiEnabled = true;

void loadSettings() {
    preferences.begin("nexus", false);

    brightness = preferences.getInt("brightness", 180);
    wifiEnabled = preferences.getBool("wifi", true);
}

void saveSettings() {
    preferences.putInt("brightness", brightness);
    preferences.putBool("wifi", wifiEnabled);
}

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

void drawHeader(const char* title, const char* status) {
    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(2, 9, title);

    display.setFont(u8g2_font_5x7_tr);
    drawRight(status, 9);

    display.drawHLine(0, 12, 128);
}

void drawFooter(const char* text) {
    display.drawHLine(0, 54, 128);
    display.setFont(u8g2_font_5x7_tr);
    drawCentered(text, 63);
}

void drawControls(
    const char* left,
    const char* middle,
    const char* right
) {
    display.drawHLine(0, 54, 128);

    display.setFont(u8g2_font_5x7_tr);

    display.drawStr(2, 63, left);
    drawCentered(middle, 63);
    drawRight(right, 63);
}

void drawProgressBar(
    int x,
    int y,
    int width,
    int height,
    float percent
) {
    percent = constrain(percent, 0.0f, 100.0f);

    display.drawFrame(x, y, width, height);

    int fill = (width - 4) * percent / 100;

    if (fill > 0) {
        display.drawBox(
            x + 2,
            y + 2,
            fill,
            height - 4
        );
    }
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

        drawProgressBar(9, 46, 110, 7, progress);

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
// Advanced button engine
// ========================================

class Button {
private:
    uint8_t pin;

    bool stableState = HIGH;
    bool lastReading = HIGH;

    bool releasedEvent = false;
    bool repeated = false;

    unsigned long lastChange = 0;
    unsigned long pressedAt = 0;
    unsigned long lastRepeat = 0;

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

        if (now - lastChange >= 25 &&
            reading != stableState) {

            stableState = reading;

            if (stableState == LOW) {
                pressedAt = now;
                lastRepeat = now;
                repeated = false;
            } else {
                releasedEvent = !repeated;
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

        if (held < 400)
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

Button upButton(BTN_UP);
Button selectButton(BTN_SELECT);
Button downButton(BTN_DOWN);

bool comboLatched = false;

// ========================================
// Wi-Fi and clock
// ========================================

unsigned long lastWiFiRetry = 0;

void startWiFi() {
    if (!wifiEnabled)
        return;

    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    configTime(
        8 * 3600,
        0,
        "pool.ntp.org",
        "time.google.com"
    );

    lastWiFiRetry = millis();
}

void stopWiFi() {
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
}

void updateWiFi() {
    if (!wifiEnabled)
        return;

    if (WiFi.status() != WL_CONNECTED &&
        millis() - lastWiFiRetry >= 30000) {

        lastWiFiRetry = millis();
        WiFi.reconnect();
    }
}

const char* wifiStatus() {
    if (!wifiEnabled)
        return "OFF";

    return WiFi.status() == WL_CONNECTED
        ? "WiFi"
        : "NO WiFi";
}

bool readLocalTime(struct tm &timeInfo) {
    time_t now = time(nullptr);

    if (now < 1700000000)
        return false;

    return localtime_r(&now, &timeInfo) != nullptr;
}

// ========================================
// Application configuration
// ========================================

const char* menuItems[] = {
    "Dashboard",
    "Clock",
    "Stopwatch",
    "Focus Timer",
    "System Monitor",
    "Settings"
};

const int MENU_COUNT = 6;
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
        stopwatchAccumulated = getStopwatchElapsed();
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

    unsigned long elapsed = getStopwatchElapsed();

    lastLapDuration = elapsed - lastLapTotal;
    lastLapTotal = elapsed;

    lapCount++;
}

void formatStopwatch(
    unsigned long elapsed,
    char* buffer,
    size_t size
) {
    snprintf(
        buffer,
        size,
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

void updateFocus() {
    if (focusState == FOCUS_RUNNING &&
        getFocusRemaining() == 0) {

        focusRemaining = 0;
        focusState = FOCUS_COMPLETE;

        activeApp = 3;
        selectedItem = 3;

        needsRedraw = true;
    }
}

// ========================================
// Mac monitoring engine
// ========================================

struct MacStats {
    float cpu = 0;
    float ram = 0;
    float battery = -1;
    float storage = 0;

    bool charging = false;
    bool online = false;
};

MacStats macStats;

portMUX_TYPE macMux = portMUX_INITIALIZER_UNLOCKED;

int monitorPage = 0;

void macMonitorTask(void* parameter) {
    while (true) {

        MacStats updated;
        bool success = false;

        if (WiFi.status() == WL_CONNECTED) {

            HTTPClient http;

            String url =
                String("http://") +
                MAC_IP +
                ":" +
                String(MAC_PORT) +
                "/stats";

            http.setConnectTimeout(1000);
            http.setTimeout(1000);

            if (http.begin(url)) {

                int response = http.GET();

                if (response == HTTP_CODE_OK) {

                    JsonDocument document;

                    DeserializationError error =
                        deserializeJson(
                            document,
                            http.getString()
                        );

                    if (!error &&
                        document["cpu"].is<float>() &&
                        document["ram"].is<float>()) {

                        updated.cpu =
                            document["cpu"].as<float>();

                        updated.ram =
                            document["ram"].as<float>();

                        updated.battery =
                            document["battery"] | -1.0f;

                        updated.storage =
                            document["storage"] | 0.0f;

                        updated.charging =
                            (document["charging"] | 0) != 0;

                        updated.online = true;

                        success = true;
                    }
                }

                http.end();
            }
        }

        portENTER_CRITICAL(&macMux);

        if (success)
            macStats = updated;
        else
            macStats.online = false;

        portEXIT_CRITICAL(&macMux);

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

MacStats getMacStats() {
    MacStats snapshot;

    portENTER_CRITICAL(&macMux);
    snapshot = macStats;
    portEXIT_CRITICAL(&macMux);

    return snapshot;
}

// ========================================
// Settings engine
// ========================================

const char* settingsItems[] = {
    "Brightness",
    "Wi-Fi",
    "Network Info",
    "System Info",
    "Restart",
    "Factory Reset"
};

const int SETTINGS_COUNT = 6;

int settingsSelected = 0;
int settingsScroll = 0;
int settingsPage = -1;

void updateSettingsScroll() {
    if (settingsSelected < settingsScroll)
        settingsScroll = settingsSelected;

    if (settingsSelected >= settingsScroll + 4)
        settingsScroll = settingsSelected - 3;
}

void adjustBrightness(int amount) {
    brightness = constrain(
        brightness + amount,
        10,
        255
    );

    display.setContrast(brightness);
}

// ========================================
// Reusable menu renderer
// ========================================

void drawList(
    const char* title,
    const char* const items[],
    int count,
    int selected,
    int offset
) {
    display.clearBuffer();

    char counter[12];

    snprintf(
        counter,
        sizeof(counter),
        "%d/%d",
        selected + 1,
        count
    );

    drawHeader(title, counter);

    display.setFont(u8g2_font_6x10_tr);

    for (int i = 0; i < 4; i++) {

        int index = offset + i;

        if (index >= count)
            break;

        int y = 14 + i * 10;

        if (index == selected) {

            display.drawBox(0, y, 123, 10);

            display.setDrawColor(0);

            display.drawStr(3, y + 8, ">");
            display.drawStr(14, y + 8, items[index]);

            display.setDrawColor(1);

        } else {
            display.drawStr(14, y + 8, items[index]);
        }
    }

    if (count > 4) {

        int thumb = 40 * 4 / count;

        int position =
            offset * (40 - thumb) / (count - 4);

        display.drawVLine(126, 14, 40);

        display.drawBox(
            125,
            14 + position,
            3,
            thumb
        );
    }

    drawControls("UP", "SELECT", "DOWN");

    display.sendBuffer();
}

void drawMenu() {
    drawList(
        "NEXUS",
        menuItems,
        MENU_COUNT,
        selectedItem,
        scrollOffset
    );
}

// ========================================
// Application 1: Dashboard
// ========================================

void drawDashboard() {
    display.clearBuffer();

    drawHeader("DASHBOARD", wifiStatus());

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

    char text[32];

    snprintf(
        text,
        sizeof(text),
        "UP: %02lu:%02lu:%02lu",
        uptime / 3600,
        (uptime / 60) % 60,
        uptime % 60
    );

    display.drawStr(2, 43, text);

    snprintf(
        text,
        sizeof(text),
        "FREE HEAP: %lu KB",
        (unsigned long)(ESP.getFreeHeap() / 1024)
    );

    display.drawStr(2, 51, text);

    drawFooter("Any 2 buttons: EXIT");

    display.sendBuffer();
}

// ========================================
// Application 2: Clock
// ========================================

void drawClock() {
    display.clearBuffer();

    drawHeader("CLOCK", wifiStatus());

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

    drawHeader(
        "STOPWATCH",
        stopwatchRunning
            ? "RUNNING"
            : getStopwatchElapsed() > 0
                ? "PAUSED"
                : "READY"
    );

    char elapsed[24];

    formatStopwatch(
        getStopwatchElapsed(),
        elapsed,
        sizeof(elapsed)
    );

    display.setFont(u8g2_font_helvB18_tr);

    if (display.getStrWidth(elapsed) > 128)
        display.setFont(u8g2_font_helvB14_tr);

    drawCentered(elapsed, 36);

    display.setFont(u8g2_font_5x7_tr);

    char lap[16];
    char lapTime[24];

    snprintf(lap, sizeof(lap), "LAP %02u", lapCount);

    formatStopwatch(
        lastLapDuration,
        lapTime,
        sizeof(lapTime)
    );

    display.drawStr(2, 49, lap);
    drawRight(lapTime, 49);

    if (stopwatchRunning) {
        drawControls("LAP", "PAUSE", "---");
    } else {
        drawControls(
            "---",
            getStopwatchElapsed() > 0
                ? "RESUME"
                : "START",
            "RESET"
        );
    }

    display.sendBuffer();
}

// ========================================
// Application 4: Focus Timer
// ========================================

void drawFocusTimer() {
    display.clearBuffer();

    const char* status[] = {
        "READY",
        "RUNNING",
        "PAUSED",
        "DONE"
    };

    drawHeader("FOCUS", status[focusState]);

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

    unsigned long remaining = getFocusRemaining();

    unsigned long seconds =
        (remaining + 999) / 1000;

    char timer[16];

    snprintf(
        timer,
        sizeof(timer),
        "%02lu:%02lu",
        seconds / 60,
        seconds % 60
    );

    display.setFont(u8g2_font_helvB18_tr);
    drawCentered(timer, 36);

    unsigned long total =
        (unsigned long)focusMinutes * 60000;

    float progress =
        (total - remaining) * 100.0f / total;

    drawProgressBar(9, 43, 110, 8, progress);

    switch (focusState) {

        case FOCUS_READY:
            drawControls("+1 MIN", "START", "-1 MIN");
            break;

        case FOCUS_RUNNING:
            drawControls("---", "PAUSE", "---");
            break;

        case FOCUS_PAUSED:
            drawControls("---", "RESUME", "RESET");
            break;

        default:
            break;
    }

    display.sendBuffer();
}

// ========================================
// Application 5: Mac System Monitor
// ========================================

void drawSystemMonitor() {
    display.clearBuffer();

    MacStats stats = getMacStats();

    drawHeader(
        "MAC MONITOR",
        stats.online ? "ONLINE" : "OFFLINE"
    );

    display.setFont(u8g2_font_5x7_tr);

    if (!stats.online) {

        drawCentered("Mac unavailable", 28);
        drawCentered("Check companion service", 39);
        drawCentered("and Wi-Fi connection", 48);

        drawFooter("Any 2 buttons: EXIT");

        display.sendBuffer();
        return;
    }

    char value[24];

    if (monitorPage == 0) {

        display.drawStr(2, 21, "CPU");

        snprintf(value, sizeof(value), "%.1f%%", stats.cpu);
        drawRight(value, 21);

        drawProgressBar(2, 24, 124, 9, stats.cpu);

        display.drawStr(2, 41, "RAM");

        snprintf(value, sizeof(value), "%.1f%%", stats.ram);
        drawRight(value, 41);

        drawProgressBar(2, 44, 124, 8, stats.ram);

    } else {

        display.drawStr(2, 23, "BATTERY");

        if (stats.battery >= 0) {
            snprintf(
                value,
                sizeof(value),
                "%.0f%%",
                stats.battery
            );
        } else {
            snprintf(value, sizeof(value), "N/A");
        }

        drawRight(value, 23);

        display.drawStr(2, 35, "STORAGE FREE");

        snprintf(
            value,
            sizeof(value),
            "%.1f GB",
            stats.storage
        );

        drawRight(value, 35);

        display.drawStr(2, 47, "POWER");

        drawRight(
            stats.battery < 0
                ? "N/A"
                : stats.charging
                    ? "AC"
                    : "BATTERY",
            47
        );
    }

    drawControls(
        "PREV",
        monitorPage == 0 ? "1/2" : "2/2",
        "NEXT"
    );

    display.sendBuffer();
}

// ========================================
// Application 6: Settings
// ========================================

void drawSettings() {
    if (settingsPage == -1) {

        drawList(
            "SETTINGS",
            settingsItems,
            SETTINGS_COUNT,
            settingsSelected,
            settingsScroll
        );

        return;
    }

    display.clearBuffer();

    char text[40];

    switch (settingsPage) {

        // Brightness
        case 0:

            drawHeader("BRIGHTNESS", "");

            snprintf(
                text,
                sizeof(text),
                "%d%%",
                brightness * 100 / 255
            );

            display.setFont(u8g2_font_helvB18_tr);
            drawCentered(text, 36);

            drawProgressBar(
                9, 43, 110, 8,
                brightness * 100.0f / 255
            );

            drawControls("+", "SAVE", "-");

            break;

        // Wi-Fi
        case 1:

            drawHeader("WI-FI", wifiStatus());

            display.setFont(u8g2_font_helvB18_tr);

            drawCentered(
                wifiEnabled ? "ENABLED" : "DISABLED",
                36
            );

            drawFooter("SELECT to toggle");

            break;

        // Network information
        case 2:

            drawHeader("NETWORK", wifiStatus());

            display.setFont(u8g2_font_5x7_tr);

            if (WiFi.status() == WL_CONNECTED) {

                display.drawStr(2, 22, "IP ADDRESS");

                String ip = WiFi.localIP().toString();

                display.drawStr(2, 32, ip.c_str());

                snprintf(
                    text,
                    sizeof(text),
                    "SIGNAL: %ld dBm",
                    (long)WiFi.RSSI()
                );

                display.drawStr(2, 42, text);

                snprintf(
                    text,
                    sizeof(text),
                    "MAC: %s",
                    MAC_IP
                );

                display.drawStr(2, 51, text);

            } else {
                drawCentered("Not connected", 35);
            }

            drawFooter("SELECT to return");

            break;

        // System information
        case 3:

            drawHeader("SYSTEM INFO", "");

            display.setFont(u8g2_font_5x7_tr);

            display.drawStr(
                2, 22,
                "FIRMWARE: " FIRMWARE_VERSION
            );

            snprintf(
                text,
                sizeof(text),
                "CPU: %u MHz",
                ESP.getCpuFreqMHz()
            );

            display.drawStr(2, 32, text);

            snprintf(
                text,
                sizeof(text),
                "FLASH: %lu MB",
                (unsigned long)(
                    ESP.getFlashChipSize() / 1048576
                )
            );

            display.drawStr(2, 42, text);

            snprintf(
                text,
                sizeof(text),
                "HEAP: %lu KB",
                (unsigned long)(
                    ESP.getFreeHeap() / 1024
                )
            );

            display.drawStr(2, 51, text);

            drawFooter("SELECT to return");

            break;

        // Restart confirmation
        case 4:

            drawHeader("RESTART", "");

            display.setFont(u8g2_font_6x10_tr);

            drawCentered("Restart NEXUS?", 33);

            drawControls("CANCEL", "YES", "CANCEL");

            break;

        // Factory reset confirmation
        case 5:

            drawHeader("FACTORY RESET", "");

            display.setFont(u8g2_font_6x10_tr);

            drawCentered("Reset preferences?", 30);

            display.setFont(u8g2_font_5x7_tr);

            drawCentered("Settings will be erased", 42);

            drawControls("CANCEL", "YES", "CANCEL");

            break;
    }

    display.sendBuffer();
}

// ========================================
// Application renderer
// ========================================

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

        case 4:
            drawSystemMonitor();
            break;

        case 5:
            drawSettings();
            break;
    }
}

// ========================================
// Navigation controller
// ========================================

void updateScroll() {
    if (selectedItem < scrollOffset)
        scrollOffset = selectedItem;

    if (selectedItem >= scrollOffset + 4)
        scrollOffset = selectedItem - 3;
}

void handleSettings(
    bool up,
    bool select,
    bool down
) {
    if (settingsPage == -1) {

        if (up)
            settingsSelected =
                (settingsSelected - 1 + SETTINGS_COUNT)
                % SETTINGS_COUNT;

        if (down)
            settingsSelected =
                (settingsSelected + 1)
                % SETTINGS_COUNT;

        updateSettingsScroll();

        if (select)
            settingsPage = settingsSelected;

    } else {

        switch (settingsPage) {

            case 0:

                if (up || upButton.autoRepeat()) {
                    adjustBrightness(10);
                    needsRedraw = true;
                }

                if (down || downButton.autoRepeat()) {
                    adjustBrightness(-10);
                    needsRedraw = true;
                }

                if (select) {
                    saveSettings();
                    settingsPage = -1;
                }

                break;

            case 1:

                if (select) {

                    wifiEnabled = !wifiEnabled;

                    if (wifiEnabled)
                        startWiFi();
                    else
                        stopWiFi();

                    saveSettings();
                }

                break;

            case 2:
            case 3:

                if (select)
                    settingsPage = -1;

                break;

            case 4:

                if (up || down)
                    settingsPage = -1;

                if (select) {
                    saveSettings();
                    ESP.restart();
                }

                break;

            case 5:

                if (up || down)
                    settingsPage = -1;

                if (select) {
                    preferences.clear();
                    ESP.restart();
                }

                break;
        }
    }

    if (up || select || down)
        needsRedraw = true;
}

void handleNavigation() {
    upButton.update();
    selectButton.update();
    downButton.update();

    int pressedCount =
        upButton.isPressed()
        + selectButton.isPressed()
        + downButton.isPressed();

    // Any two buttons: global exit
    if (pressedCount >= 2) {

        if (!comboLatched) {

            comboLatched = true;

            if (activeApp == 5) {

                saveSettings();

                if (settingsPage != -1)
                    settingsPage = -1;
                else
                    activeApp = -1;

            } else {
                activeApp = -1;
            }

            updateScroll();
            needsRedraw = true;
        }

        return;
    }

    if (comboLatched) {

        if (pressedCount == 0)
            comboLatched = false;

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
        }

        if (down) {
            selectedItem =
                (selectedItem + 1) % MENU_COUNT;
        }

        if (select) {
            activeApp = selectedItem;
            settingsPage = -1;
        }

        updateScroll();

        if (up || down || select)
            needsRedraw = true;

        return;
    }

    // Stopwatch
    if (activeApp == 2) {

        if (select)
            toggleStopwatch();

        if (up && stopwatchRunning)
            recordLap();

        if (down && !stopwatchRunning)
            resetStopwatch();

        if (up || down || select)
            needsRedraw = true;
    }

    // Focus timer
    if (activeApp == 3) {

        if (focusState == FOCUS_READY) {

            if (up || upButton.autoRepeat()) {
                adjustFocus(1);
                needsRedraw = true;
            }

            if (down || downButton.autoRepeat()) {
                adjustFocus(-1);
                needsRedraw = true;
            }

        } else if (down &&
                   focusState == FOCUS_PAUSED) {

            resetFocus();
            needsRedraw = true;
        }

        if (select) {
            toggleFocus();
            needsRedraw = true;
        }
    }

    // Mac monitor
    if (activeApp == 4) {

        if (up || down) {
            monitorPage = 1 - monitorPage;
            needsRedraw = true;
        }
    }

    // Settings
    if (activeApp == 5) {
        handleSettings(up, select, down);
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

    loadSettings();

    display.begin();
    display.setContrast(brightness);

    startWiFi();

    bootAnimation();

    // Separate task prevents HTTP requests
    // from freezing the user interface.
    xTaskCreatePinnedToCore(
        macMonitorTask,
        "MacMonitor",
        8192,
        nullptr,
        1,
        nullptr,
        0
    );

    needsRedraw = true;

    Serial.println("NEXUS V0.8.0 ONLINE");
}

void loop() {
    updateWiFi();
    updateFocus();
    handleNavigation();

    unsigned long now = millis();

    unsigned long refreshInterval = 0;

    if (activeApp == 0 || activeApp == 1)
        refreshInterval = 1000;

    if (activeApp == 2 && stopwatchRunning)
        refreshInterval = 40;

    if (activeApp == 3 &&
        (focusState == FOCUS_RUNNING ||
         focusState == FOCUS_COMPLETE))
        refreshInterval = 100;

    if (activeApp == 4)
        refreshInterval = 1000;

    if (activeApp == 5 && settingsPage >= 1)
        refreshInterval = 1000;

    if (refreshInterval > 0 &&
        now - lastRefresh >= refreshInterval) {

        lastRefresh = now;
        needsRedraw = true;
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