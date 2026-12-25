#pragma once
#include "../transport.h"
#include "zigbee_analog_extended.h"
#include "../../config/config.h"

class ZigbeeTransport final : public Transport {
public:
    bool begin() override;
    void resetNetwork();
    bool serviceOTA();
    bool isConnected() override;
    void publish(const SensorFrame& frame) override;
private:
    ZigbeeAnalogExtended hopperSensor{config::SENSOR_ENDPOINT};
};
