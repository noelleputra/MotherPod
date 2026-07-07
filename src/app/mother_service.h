#pragma once

#include "communication/esp_now_receiver.h"
#include "data/node_store.h"
#include "web/web_server.h"

class MotherService {
public:
    void begin();
    void loop();

private:
    NodeStore nodeStore;
    EspNowReceiver espNowReceiver;
    MotherWebServer webServer;
};
