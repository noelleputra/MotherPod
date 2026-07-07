#pragma once

#include <WebServer.h>
#include "config/config.h"
#include "data/node_store.h"

// Serves the dashboard page and a small JSON API that exposes whatever
// NodeStore currently holds. Read-only: the web layer never touches
// ESP-NOW directly, it only reads what EspNowReceiver already stored.
class MotherWebServer {
public:
    void begin(NodeStore &store);
    void loop();

private:
    void handleRoot();
    void handleApiNodes();

    WebServer server{config::WEB_SERVER_PORT};
    NodeStore *nodeStore = nullptr;
};
