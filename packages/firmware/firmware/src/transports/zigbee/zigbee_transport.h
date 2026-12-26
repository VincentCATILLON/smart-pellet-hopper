#pragma once
#include "../transport.h"
#include "../../processing/distance_debounce.h"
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
    DistanceDebounce debounce;
    std::optional<float> pendingReport;
    ZigbeeAnalogExtended hopperSensor{config::SENSOR_ENDPOINT};
};
