#pragma once
#include "sensor.h"

// Placeholder: physical driver not yet implemented.
class VL53L5CXSensor final : public Sensor {
public:
    bool begin() override { return false; }
    bool isReady() override { return false; }
    Grid<8> read() override;
};
