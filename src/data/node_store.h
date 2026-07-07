#pragma once

#include <Arduino.h>
#include "config/config.h"
#include "config/protocol.h"

struct NodeReading {
    uint8_t nodeId = 0;
    uint8_t soil1 = 0;
    uint8_t soil2 = 0;
    uint32_t linkPodTimestamp = 0; // millis() on LinkPod when it was sent
    unsigned long lastSeenMs = 0;  // millis() on MotherPod when it arrived
    bool valid = false;
};

// Keeps the latest reading per LinkPod-forwarded node so the web layer
// always has something to serve, even between ESP-NOW packets.
class NodeStore {
public:
    void update(const protocol::SensorPacket &packet);
    uint8_t count() const;
    const NodeReading &at(uint8_t index) const;
    bool isOnline(const NodeReading &reading) const;

private:
    NodeReading readings[config::MAX_NODES];
    uint8_t usedCount = 0;

    int findSlot(uint8_t nodeId) const;
};
