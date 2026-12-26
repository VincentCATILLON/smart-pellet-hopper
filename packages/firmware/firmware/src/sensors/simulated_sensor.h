#pragma once
#include "sensor.h"
#include "../config/config.h"

class SimulatedSensor final : public Sensor {
public:
    bool begin() override { return true; }
    bool isReady() override { return true; }
    Grid<8> read() override;
private:
    uint16_t simulationDistance = config::SIMULATION_MIN_DISTANCE_MM;
};
