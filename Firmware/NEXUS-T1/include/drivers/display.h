#pragma once

#include <U8g2lib.h>

extern U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI display;

void beginDisplay(int brightness);
void beginBootAnimation();
bool updateBootAnimation();
void drawCentered(const char* text, int y);
void drawRight(const char* text, int y);
void drawHeader(const char* title, const char* status);
void drawFooter(const char* text);
void drawControls(const char* left, const char* middle, const char* right);
void drawProgressBar(int x, int y, int width, int height, float percent);
