#include "app/mother_service.h"
#include "config/pin.h"

void MotherService::begin() {
    pinMode(pin::LED_PIN, OUTPUT);
    digitalWrite(pin::LED_PIN, LOW);

    // Order matters: EspNowReceiver::begin() sets up the AP + WiFi mode
    // that MotherWebServer relies on, so it must run first.
    espNowReceiver.begin(nodeStore);
    webServer.begin(nodeStore);
}

void MotherService::loop() {
    webServer.loop();

    // Simple heartbeat: LED on whenever at least one node is currently
    // reporting in, off when everything's gone quiet.
    bool anyOnline = false;
    const uint8_t total = nodeStore.count();
    for (uint8_t i = 0; i < total; ++i) {
        if (nodeStore.isOnline(nodeStore.at(i))) {
            anyOnline = true;
            break;
        }
    }
    digitalWrite(pin::LED_PIN, anyOnline ? HIGH : LOW);
}
