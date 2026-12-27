#include "services/telemetry.h"
#include "config.h"
#include "services/local_config.h"

#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>

namespace {
MacStats macStats;
portMUX_TYPE macMux = portMUX_INITIALIZER_UNLOCKED;

void macMonitorTask(void*) {
    while (true) {

        MacStats updated;
        bool success = false;

        if (MAC_IP[0] && WiFi.status() == WL_CONNECTED) {

            HTTPClient http;

            String url =
                String("http://") +
                MAC_IP +
                ":" +
                String(MAC_PORT) +
                "/stats";

            http.setConnectTimeout(Config::HTTP_TIMEOUT_MS);
            http.setTimeout(Config::HTTP_TIMEOUT_MS);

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

        vTaskDelay(pdMS_TO_TICKS(Config::TELEMETRY_INTERVAL_MS));
    }
}
}

bool beginTelemetry() {
    // HTTP polling stays off the Arduino UI task.
    return xTaskCreatePinnedToCore(macMonitorTask, "MacMonitor", 8192,
                                  nullptr, 1, nullptr, 0) == pdPASS;
}

MacStats getMacStats() {
    MacStats snapshot;

    portENTER_CRITICAL(&macMux);
    snapshot = macStats;
    portEXIT_CRITICAL(&macMux);

    return snapshot;
}
