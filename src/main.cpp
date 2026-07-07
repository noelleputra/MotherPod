#include "app/mother_service.h"

MotherService motherService;

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("MotherPod start");
    motherService.begin();
}

void loop() {
    motherService.loop();
}
