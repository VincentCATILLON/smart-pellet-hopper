#include "vl53l5cx_sensor.h"
#include "../config/config.h"

Grid<8> VL53L5CXSensor::read() {
    Grid<8> grid{};
    for (auto& row : grid.raw) row.fill(config::INVALID_DISTANCE);
    return grid;
}
