#pragma once

#include <Arduino.h>

namespace pin {
    // Status LED -- flips every time a fresh ESP-NOW packet arrives, so
    // you can see MotherPod is alive without opening the serial monitor.
    constexpr uint8_t LED_PIN = 2;
}
