#pragma once

struct MacStats {
    float cpu = 0;
    float ram = 0;
    float battery = -1;
    float storage = 0;

    bool charging = false;
    bool online = false;
};

bool beginTelemetry();
MacStats getMacStats();
