#include <Arduino.h>
#include "simulated_sensor.h"

Grid<8> SimulatedSensor::read() {
    Grid<8> grid{};
    for (size_t row = 0; row < config::GRID_SIZE; ++row) {
        for (size_t col = 0; col < config::GRID_SIZE; ++col) {
            const float dx = static_cast<float>(col) - 3.5f;
            const float dy = static_cast<float>(row) - 3.5f;
            const float depression = 30.0f * expf(-(dx * dx + dy * dy) / 5.0f);
            float distance = simulationDistance + depression + random(-8, 9);
            distance = fmaxf(config::SIMULATION_MIN_DISTANCE_MM, distance);
            distance = fminf(config::SIMULATION_MAX_DISTANCE_MM, distance);
            grid.raw[row][col] = static_cast<uint16_t>(roundf(distance));
        }
    }
    simulationDistance += config::SIMULATION_STEP_MM;
    if (simulationDistance > config::SIMULATION_MAX_DISTANCE_MM) {
        simulationDistance = config::SIMULATION_MIN_DISTANCE_MM;
    }
    return grid;
}
