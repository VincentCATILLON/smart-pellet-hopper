#pragma once
#include <cstddef>
#include <cstdint>

namespace config {
constexpr bool SIMULATION_MODE = false;
constexpr uint8_t SENSOR_SDA_PIN = 1;
constexpr uint8_t SENSOR_SCL_PIN = 2;
constexpr uint32_t SENSOR_I2C_HZ = 400000;
constexpr uint8_t SENSOR_I2C_ADDRESS = 0x29;
constexpr uint8_t SENSOR_RANGING_HZ = 5;
constexpr size_t GRID_SIZE = 8;
constexpr uint8_t SENSOR_ENDPOINT = 1;
constexpr uint32_t SAMPLE_INTERVAL_MS = 5000;
constexpr uint32_t CHANGE_DEBOUNCE_MS = 5 * 60 * 1000;
constexpr uint16_t DISTANCE_TOLERANCE_MM = 10;
constexpr float HORIZONTAL_FOV_DEG = 45.0f;
constexpr float VERTICAL_FOV_DEG = 45.0f;
constexpr uint16_t INVALID_DISTANCE = 0xFFFF;
constexpr uint16_t SIMULATION_MIN_DISTANCE_MM = 50;
constexpr uint16_t SIMULATION_MAX_DISTANCE_MM = 650;
constexpr uint16_t SIMULATION_STEP_MM = 10;
// Zigbee2MQTT matches the converter by this model ID.
constexpr char MANUFACTURER[] = "VincentCATILLON";
constexpr char MODEL[] = "SMART-PELLET-HOPPER";
}
