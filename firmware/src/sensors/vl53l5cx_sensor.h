#pragma once
#include "sensor.h"
#include <SparkFun_VL53L5CX_Library.h>

class VL53L5CXSensor final : public Sensor {
public:
    bool begin() override;
    bool isReady() override;
    Grid<8> read() override;

private:
    SparkFun_VL53L5CX sensor;
    VL53L5CX_ResultsData measurement{};
};
