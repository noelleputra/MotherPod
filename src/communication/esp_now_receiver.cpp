#include <cstring>
#include <WiFi.h>
#include <esp_wifi.h>

#include "communication/esp_now_receiver.h"
#include "config/config.h"
#include "config/protocol.h"
#include "config/pin.h"

EspNowReceiver *EspNowReceiver::activeInstance = nullptr;

void EspNowReceiver::begin(NodeStore &store) {
    nodeStore = &store;
    activeInstance = this;

    // WIFI_AP_STA: AP half serves the dashboard to browsers, STA half
    // is what ESP-NOW actually transmits/receives on. Both must sit on
    // the same channel as LinkPod for packets to be seen at all.
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAP(config::AP_SSID, config::AP_PASSWORD, config::ESPNOW_WIFI_CHANNEL);
    esp_wifi_set_channel(config::ESPNOW_WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE);

    if (esp_now_init() != ESP_OK) {
        Serial.println("ESP-NOW init failed");
        return;
    }

    esp_now_register_recv_cb(EspNowReceiver::onDataRecvTrampoline);

    // Not strictly required to receive broadcasts on every IDF version,
    // but registering the broadcast address as a peer keeps behavior
    // consistent across core versions.
    esp_now_peer_info_t peerInfo{};
    const uint8_t broadcastAddress[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    std::memcpy(peerInfo.peer_addr, broadcastAddress, sizeof(broadcastAddress));
    peerInfo.channel = config::ESPNOW_WIFI_CHANNEL;
    peerInfo.encrypt = false;
    esp_now_add_peer(&peerInfo);

    Serial.printf("ESP-NOW receiver ready on channel %u\n", config::ESPNOW_WIFI_CHANNEL);
}

void EspNowReceiver::onDataRecvTrampoline(const uint8_t *mac, const uint8_t *incomingData, int len) {
    if (activeInstance != nullptr) {
        activeInstance->handlePacket(mac, incomingData, len);
    }
}

void EspNowReceiver::handlePacket(const uint8_t *mac, const uint8_t *incomingData, int len) {
    (void)mac;

    if (len != sizeof(protocol::SensorPacket) || nodeStore == nullptr) {
        Serial.printf("ESP-NOW: dropped packet with unexpected size %d\n", len);
        return;
    }

    protocol::SensorPacket packet{};
    std::memcpy(&packet, incomingData, sizeof(packet));
    nodeStore->update(packet);

    Serial.printf("[N%u] soil1=%u soil2=%u\n", packet.nodeId, packet.soil1, packet.soil2);
}
