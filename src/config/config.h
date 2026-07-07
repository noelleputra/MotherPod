#pragma once

#include <Arduino.h>

// Pin numbers live in config/pin.h only, mirroring LinkPod's convention.
namespace config {
    // MotherPod hosts its own WiFi hotspot so the dashboard works even
    // without a router nearby. Connect a phone/laptop to this SSID and
    // open http://192.168.4.1/
    constexpr char AP_SSID[] = "MotherPod";
    constexpr char AP_PASSWORD[] = "plantpod123"; // 8+ chars required by WPA2
    constexpr uint16_t WEB_SERVER_PORT = 80;

    // ESP-NOW peers must share the same WiFi channel. LinkPod never pins
    // one explicitly, so it sits on whatever channel its radio defaults
    // to (channel 1) when not connected to a router. Keep this at 1 to
    // match -- if you ever change it here, change LinkPod's EspNow::begin()
    // to call esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE) with the same value.
    constexpr uint8_t ESPNOW_WIFI_CHANNEL = 1;

    // A node with no packet in this long is shown as "offline" on the
    // dashboard instead of silently keeping its last stale reading.
    constexpr uint32_t NODE_STALE_TIMEOUT_MS = 5000;

    constexpr uint8_t MAX_NODES = 8;
}
