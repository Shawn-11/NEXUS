#pragma once

#include <Arduino.h>

#define DEVICE_NAME "NEXUS-T2"
#define FIRMWARE_VERSION "V1.2.2-dev"

// LCD configuration
constexpr uint8_t LCD_ADDRESS = 0x27;
constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;

constexpr uint8_t PIN_SDA = 21;
constexpr uint8_t PIN_SCL = 22;

constexpr uint32_t SERIAL_BAUD = 115200;

namespace Config {

constexpr uint8_t BTN_UP = 25;
constexpr uint8_t BTN_SELECT = 26;
constexpr uint8_t BTN_DOWN = 27;

constexpr unsigned long DEBOUNCE_MS = 25;
constexpr unsigned long REPEAT_START_MS = 400;

constexpr int DEFAULT_FOCUS_MINUTES = 25;

constexpr unsigned long WIFI_RETRY_MS = 30000;
constexpr unsigned long TELEMETRY_INTERVAL_MS = 2000;

constexpr int HTTP_TIMEOUT_MS = 1000;
constexpr long UTC_OFFSET_SECONDS = 8L * 3600;

constexpr int DEFAULT_BRIGHTNESS = 255;
constexpr int MIN_BRIGHTNESS = 0;
constexpr int MAX_BRIGHTNESS = 255;

}