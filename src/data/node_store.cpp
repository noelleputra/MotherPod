#include "data/node_store.h"

void NodeStore::update(const protocol::SensorPacket &packet) {
    int slot = findSlot(packet.nodeId);

    if (slot < 0) {
        // New node we haven't seen before -- take the next free slot.
        // If the store is full, the oldest-looking slot (index 0..N)
        // is simply not replaced; raise config::MAX_NODES if you add
        // more LinkPods/nodes than that.
        if (usedCount >= config::MAX_NODES) {
            return;
        }
        slot = usedCount;
        ++usedCount;
    }

    readings[slot].nodeId = packet.nodeId;
    readings[slot].soil1 = packet.soil1;
    readings[slot].soil2 = packet.soil2;
    readings[slot].linkPodTimestamp = packet.timestamp;
    readings[slot].lastSeenMs = millis();
    readings[slot].valid = true;
}

uint8_t NodeStore::count() const {
    return usedCount;
}

const NodeReading &NodeStore::at(uint8_t index) const {
    return readings[index];
}

bool NodeStore::isOnline(const NodeReading &reading) const {
    if (!reading.valid) {
        return false;
    }
    return (millis() - reading.lastSeenMs) < config::NODE_STALE_TIMEOUT_MS;
}

int NodeStore::findSlot(uint8_t nodeId) const {
    for (uint8_t i = 0; i < usedCount; ++i) {
        if (readings[i].nodeId == nodeId) {
            return i;
        }
    }
    return -1;
}
