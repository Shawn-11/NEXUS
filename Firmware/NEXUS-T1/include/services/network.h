#pragma once

#include <time.h>

void startWiFi();
void stopWiFi();
void updateWiFi();
const char* wifiStatus();
bool readLocalTime(struct tm& timeInfo);
const char* companionHost();
