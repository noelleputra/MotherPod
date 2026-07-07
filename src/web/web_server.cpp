#include <WiFi.h>

#include "web/web_server.h"
#include "web/web_page.h"

void MotherWebServer::begin(NodeStore &store) {
    nodeStore = &store;

    server.on("/", HTTP_GET, [this]() { handleRoot(); });
    server.on("/api/nodes", HTTP_GET, [this]() { handleApiNodes(); });
    server.begin();

    Serial.printf("Web server ready at http://%s/\n", WiFi.softAPIP().toString().c_str());
}

void MotherWebServer::loop() {
    server.handleClient();
}

void MotherWebServer::handleRoot() {
    server.send_P(200, "text/html", WEB_PAGE_HTML);
}

void MotherWebServer::handleApiNodes() {
    if (nodeStore == nullptr) {
        server.send(200, "application/json", "[]");
        return;
    }

    String json = "[";
    const uint8_t total = nodeStore->count();

    for (uint8_t i = 0; i < total; ++i) {
        const NodeReading &reading = nodeStore->at(i);
        if (i > 0) {
            json += ",";
        }

        json += "{";
        json += "\"nodeId\":" + String(reading.nodeId) + ",";
        json += "\"soil1\":" + String(reading.soil1) + ",";
        json += "\"soil2\":" + String(reading.soil2) + ",";
        json += "\"ageMs\":" + String(millis() - reading.lastSeenMs) + ",";
        json += "\"online\":" + String(nodeStore->isOnline(reading) ? "true" : "false");
        json += "}";
    }

    json += "]";
    server.send(200, "application/json", json);
}
