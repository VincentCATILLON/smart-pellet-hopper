#include "../../config/ota.h"
#include <atomic>
#include <Arduino.h>
#include "Zigbee.h"
#include "ezbee/zcl/cluster/analog_input_desc.h"
#include "zigbee_transport.h"

#ifndef ZIGBEE_MODE_ED
#error "Zigbee end device mode is not selected"
#endif

static std::atomic<bool> updating{false};

bool ZigbeeTransport::serviceOTA() {
    static bool connected = false;
    const bool online = isConnected();
    if (online && !connected) {
        hasReported = false;
        hopperSensor.requestOTAUpdate();
    }
    connected = online;
    return updating.load();
}

bool ZigbeeTransport::begin() {
    if (!Zigbee.role(ZIGBEE_END_DEVICE)) return false;
    if (!hopperSensor.setManufacturerAndModel(config::MANUFACTURER, config::MODEL)) return false;
    if (!hopperSensor.setDeviceInfo(ota::VERSION, ota::FILE_VERSION, ota::HARDWARE_VERSION)) return false;
    if (!hopperSensor.addAnalogInput()) return false;
    if (!hopperSensor.setAnalogInputApplication(0x00FF0000)) return false;
    if (!hopperSensor.setAnalogInputEngineeringUnits(30)) return false;
    hopperSensor.setAnalogInputDescription("Pellet distance");
    hopperSensor.setAnalogInputResolution(0.01f);
    if (!hopperSensor.addOTAClient(ota::FILE_VERSION, 0xFFFFFFFF, ota::HARDWARE_VERSION, ota::MANUFACTURER, ota::IMAGE_TYPE)) return false;
    hopperSensor.onOTAStateChange([](bool active) {
        updating.store(active);
        Serial.println(active ? "OTA started" : "OTA stopped");
    });
    hopperSensor.onOTAComplete([](bool success) {
        Serial.println(success ? "OTA complete" : "OTA failed");
    });
    if (!Zigbee.addEndpoint(&hopperSensor)) return false;
    // Allow several rejoin scans when the coordinator is slow to respond.
    Zigbee.setTimeout(pdMS_TO_TICKS(90000));
    return Zigbee.begin();
}

void ZigbeeTransport::publish(const SensorFrame& frame) {
    if (!Zigbee.connected()) {
        Serial.println("Zigbee not connected");
        return;
    }
    // Sample independently so OTA validation and sensor recovery stay responsive.
    const uint32_t now = millis();
    if (hasReported && now - lastReport < config::REPORT_INTERVAL_MS) return;
    const float distance = frame.grid4x4.computed.averageDistanceMm;
    if (!std::isfinite(distance)) return;
    hopperSensor.setAnalogInput(distance);
    if (!hopperSensor.reportAnalogInput()) {
        if (hopperSensor.reportAnalogInputToCoordinator()) {
            Serial.printf("Zigbee report to coordinator: %.2f mm (4x4 average)\n", distance);
        } else {
            Serial.println("Zigbee report failed (bound and direct)");
            return;
        }
    } else {
        Serial.printf("Zigbee report: %.2f mm (4x4 average)\n", distance);
    }
    lastReport = now;
    hasReported = true;
}

bool ZigbeeTransport::isConnected() { return Zigbee.connected(); }

void ZigbeeTransport::resetNetwork() {
    if (updating.load()) return;
    Serial.println("Resetting Zigbee network settings and restarting");
    Serial.flush();
    Zigbee.factoryReset();
}
