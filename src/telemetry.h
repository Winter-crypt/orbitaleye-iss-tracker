#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <esp_http_client.h>
#include <esp_crt_bundle.h>
#include <time.h>
#include <cmath>
#include <cstring>

namespace telemetry {
struct Position {
    float lat, lon;
    uint32_t timestamp;
};

struct Response {
    String body;
    bool failed = false;
};

inline esp_err_t receive(esp_http_client_event_t *event) {
    if (event->event_id != HTTP_EVENT_ON_DATA) return ESP_OK;
    auto &response = *static_cast<Response *>(event->user_data);
    if (response.failed || event->data_len < 0 ||
        static_cast<size_t>(event->data_len) > 16384U - response.body.length() ||
        !response.body.concat(static_cast<const char *>(event->data), event->data_len)) {
        response.failed = true;
        return ESP_FAIL;
    }
    return ESP_OK;
}

inline bool readJson(const char *url, JsonDocument &result, const JsonDocument &filter) {
    if (WiFi.status() != WL_CONNECTED || strncmp(url, "https://", 8) != 0) return false;
    // Start SNTP once after Wi-Fi connects. Retry on the next poll if time is unset.
    static bool syncing = false;
    if (!syncing) {
        configTime(0, 0, "pool.ntp.org", "time.google.com");
        syncing = true;
    }
    if (time(nullptr) < 1704067200) return false;

    Response response;
    esp_http_client_config_t config = {};
    config.url = url;
    config.timeout_ms = 6000;
    config.disable_auto_redirect = true;
    config.crt_bundle_attach = esp_crt_bundle_attach;
    config.event_handler = receive;
    config.user_data = &response;
    auto client = esp_http_client_init(&config);
    if (!client) return false;
    const bool success = esp_http_client_perform(client) == ESP_OK &&
                         esp_http_client_get_status_code(client) == 200 &&
                         !response.failed;
    esp_http_client_cleanup(client);
    return success && !deserializeJson(result, response.body,
                                         DeserializationOption::Filter(filter));
}

inline bool position(Position &out) {
    JsonDocument doc, filter;
    filter["latitude"] = true;
    filter["longitude"] = true;
    filter["timestamp"] = true;
    if (!readJson("https://api.wheretheiss.at/v1/satellites/25544", doc, filter) ||
        !doc["latitude"].is<float>() || !doc["longitude"].is<float>() ||
        !doc["timestamp"].is<uint32_t>()) return false;
    const Position next = {doc["latitude"].as<float>(), doc["longitude"].as<float>(),
                           doc["timestamp"].as<uint32_t>()};
    if (!std::isfinite(next.lat) || !std::isfinite(next.lon) ||
        fabsf(next.lat) > 90 || fabsf(next.lon) > 180 || !next.timestamp) return false;
    out = next;
    return true;
}

inline int crew(String (&names)[10]) {
    JsonDocument doc, filter;
    filter["people"][0]["name"] = true;
    filter["people"][0]["iss"] = true;
    if (!readJson("https://corquaid.github.io/international-space-station-APIs/JSON/people-in-space.json",
                  doc, filter)) return 0;
    int count = 0;
    for (JsonObject person : doc["people"].as<JsonArray>()) {
        const char *name = person["name"];
        if (person["iss"] == true && name && *name && strlen(name) <= 80) {
            names[count++] = name;
            if (count == 10) break;
        }
    }
    return count;
}
} // namespace telemetry
