#include "vl53l5cx_sensor.h"
#include "../config/config.h"

bool VL53L5CXSensor::begin() {
    if (!Wire.begin(config::SENSOR_SDA_PIN, config::SENSOR_SCL_PIN)) {
        Serial.println("VL53L5CX: failed to start I2C bus");
        return false;
    }
    Wire.setClock(config::SENSOR_I2C_HZ);
    sensor.setErrorCallback([](SF_VL53L5CX_ERROR_TYPE error, uint32_t detail) {
        Serial.printf("VL53L5CX error %u (detail %lu)\n",
                      static_cast<unsigned>(error), static_cast<unsigned long>(detail));
    });
    return sensor.begin(config::SENSOR_I2C_ADDRESS, Wire) &&
           sensor.setResolution(VL53L5CX_RESOLUTION_8X8) &&
           sensor.setRangingFrequency(config::SENSOR_RANGING_HZ) &&
           sensor.startRanging();
}

bool VL53L5CXSensor::isReady() {
    return sensor.isDataReady();
}

Grid<8> VL53L5CXSensor::read() {
    Grid<8> grid{};
    for (auto& row : grid.raw) row.fill(config::INVALID_DISTANCE);
    if (!sensor.getRangingData(&measurement)) return grid;

    for (size_t zone = 0; zone < VL53L5CX_RESOLUTION_8X8; ++zone) {
        const size_t target = zone * VL53L5CX_NB_TARGET_PER_ZONE;
        const auto status = measurement.target_status[target];
        const auto distance = measurement.distance_mm[target];
        if (measurement.nb_target_detected[zone] > 0 &&
            (status == 5 || status == 9) && distance > 0) {
            grid.raw[zone / config::GRID_SIZE][zone % config::GRID_SIZE] = distance;
        }
    }
    return grid;
}
