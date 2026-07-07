#pragma once

#include <Arduino.h>

// Must stay byte-for-byte identical to LinkPod/src/config/protocol.h --
// this is the wire format LinkPod sends over ESP-NOW. If you change one
// side, change the other.
namespace protocol {
    struct SensorPacket {
        uint8_t nodeId;
        uint8_t soil1;
        uint8_t soil2;
        uint32_t timestamp;
    };
}
