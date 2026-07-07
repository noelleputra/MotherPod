#pragma once

#include <Arduino.h>
#include <esp_now.h>
#include "data/node_store.h"

// Puts the radio in ESP-NOW receive mode and feeds every incoming
// LinkPod packet into a NodeStore. LinkPod broadcasts (no pairing
// needed), so this only has to listen -- it never calls esp_now_send.
class EspNowReceiver {
public:
    void begin(NodeStore &store);

private:
    // esp_now's C callback API has no user-data pointer, so we route it
    // through this static trampoline into the one instance that's live.
    static void onDataRecvTrampoline(const uint8_t *mac, const uint8_t *incomingData, int len);
    void handlePacket(const uint8_t *mac, const uint8_t *incomingData, int len);

    static EspNowReceiver *activeInstance;
    NodeStore *nodeStore = nullptr;
};
