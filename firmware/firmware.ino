#include <Arduino.h>
#include "src/config/config.h"
#include "src/sensors/simulated_sensor.h"
#include "src/sensors/vl53l5cx_sensor.h"
#include "src/processing/grid_processor.h"
#include "src/serializers/json_serializer.h"
#include "src/transports/zigbee/zigbee_transport.h"

SimulatedSensor simulatedSensor;
VL53L5CXSensor physicalSensor;
Sensor& sensor = config::SIMULATION_MODE ? static_cast<Sensor&>(simulatedSensor) : static_cast<Sensor&>(physicalSensor);
ZigbeeTransport zigbee;
Transport& transport = zigbee;

uint32_t lastReport = 0;
uint32_t sequence = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);
    randomSeed(micros());
    if (!sensor.begin()) {
        Serial.println("Sensor initialization failed (physical driver not implemented)");
        while (true) delay(1000);
    }
    Serial.println("Initializing Zigbee...");
    if (!transport.begin()) {
        Serial.println("Zigbee initialization failed");
        delay(3000);
        ESP.restart();
    }
    Serial.println("Sensor ready");
}

void loop() {
    const uint32_t now = millis();
    if (now - lastReport < config::REPORT_INTERVAL_MS) {
        delay(10);
        return;
    }
    if (!sensor.isReady()) { delay(10); return; }
    lastReport = now;
    const auto raw = sensor.read();
    const auto frame = computeFrame(raw, ++sequence);
    printFrameJson(frame);
    transport.publish(frame);
}
