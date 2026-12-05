#include <Arduino.h>
#include "Zigbee.h"
#include "ezbee/zcl/cluster/analog_input_desc.h"
#include "zigbee_transport.h"

#ifndef ZIGBEE_MODE_ED
#error "Zigbee end device mode is not selected"
#endif

bool ZigbeeTransport::begin() {
    if (!Zigbee.role(ZIGBEE_END_DEVICE)) return false;
    hopperSensor.setManufacturerAndModel(config::MANUFACTURER, config::MODEL);
    if (!hopperSensor.addAnalogInput()) return false;
    if (!hopperSensor.setAnalogInputApplication(0x00FF0000)) return false;
    if (!hopperSensor.setAnalogInputEngineeringUnits(30)) return false;
    hopperSensor.setAnalogInputDescription("Pellet distance");
    hopperSensor.setAnalogInputResolution(0.01f);
    if (!Zigbee.addEndpoint(&hopperSensor)) return false;
    return Zigbee.begin();
}

void ZigbeeTransport::publish(const SensorFrame& frame) {
    if (!Zigbee.connected()) {
        Serial.println("Zigbee not connected");
        return;
    }
    // Temporary transport: full frame remains available over USB.
    const float distance = frame.grid4x4.computed.averageDistanceMm;
    if (!std::isfinite(distance)) return;
    hopperSensor.setAnalogInput(distance);
    if (!hopperSensor.reportAnalogInput()) {
        if (hopperSensor.reportAnalogInputToCoordinator()) {
            Serial.printf("Zigbee report to coordinator: %.2f mm (4x4 average)\n", distance);
        } else {
            Serial.println("Zigbee report failed (bound and direct)");
        }
        return;
    }
    Serial.printf("Zigbee report: %.2f mm (4x4 average)\n", distance);
}

bool ZigbeeTransport::isConnected() { return Zigbee.connected(); }
