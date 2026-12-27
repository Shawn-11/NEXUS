#pragma once

#include <Arduino.h>

#define NEXUS_VERSION "V1.0.0-dev"

namespace Config {
constexpr uint8_t OLED_CLK = 18;
constexpr uint8_t OLED_DATA = 23;
constexpr uint8_t OLED_RES = 16;
constexpr uint8_t OLED_DC = 17;
constexpr uint8_t OLED_CS = 21;
constexpr uint8_t BTN_UP = 25;
constexpr uint8_t BTN_SELECT = 26;
constexpr uint8_t BTN_DOWN = 27;

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;
constexpr int VISIBLE_ITEMS = 4;
constexpr int DEFAULT_BRIGHTNESS = 180;
constexpr int MIN_BRIGHTNESS = 10;
constexpr int MAX_BRIGHTNESS = 255;
constexpr unsigned long DEBOUNCE_MS = 25;
constexpr unsigned long REPEAT_START_MS = 400;
constexpr unsigned long WIFI_RETRY_MS = 30000;
constexpr unsigned long TELEMETRY_INTERVAL_MS = 2000;
constexpr int HTTP_TIMEOUT_MS = 1000;
constexpr long UTC_OFFSET_SECONDS = 8L * 3600;
constexpr int DEFAULT_FOCUS_MINUTES = 25;
}
