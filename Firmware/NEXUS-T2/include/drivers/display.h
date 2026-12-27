#pragma once

#include <Arduino.h>

void beginDisplay();
void clearDisplay();
void setBacklight(bool enabled);
void displayLine(uint8_t row, const String& text);
void displayScreen(const String& top, const String& bottom);