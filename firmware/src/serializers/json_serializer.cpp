#include <Arduino.h>
#include "json_serializer.h"
#include "../helpers/distance.h"

namespace {
void printFloat(float value) {
    if (!std::isfinite(value)) Serial.print("null");
    else Serial.print(value, 2);
}

template <size_t N>
void printGrid(const Grid<N>& grid) {
    Serial.print("{\"raw\":[");
    for (size_t row = 0; row < N; ++row) {
        if (row) Serial.print(',');
        Serial.print('[');
        for (size_t col = 0; col < N; ++col) {
            if (col) Serial.print(',');
            const auto distance = grid.raw[row][col];
            if (isValidDistance(distance)) Serial.print(distance);
            else Serial.print("null");
        }
        Serial.print(']');
    }
    Serial.print("],\"computed\":{\"average_distance_mm\":");
    printFloat(grid.computed.averageDistanceMm);
    Serial.print(",\"observed_empty_volume_ml\":");
    printFloat(grid.computed.observedEmptyVolumeMl);
    Serial.print(",\"valid_zones\":");
    Serial.print(grid.computed.validZones);
    Serial.print("}}");
}
}

void printFrameJson(const SensorFrame& frame) {
    Serial.print("{\"schema_version\":1,\"sequence\":");
    Serial.print(frame.sequence);
    Serial.print(",\"simulation\":");
    Serial.print(frame.simulation ? "true" : "false");
    Serial.print(",\"grid\":{\"8x8\":");
    printGrid(frame.grid8x8);
    Serial.print(",\"6x6\":");
    printGrid(frame.grid6x6);
    Serial.print(",\"4x4\":");
    printGrid(frame.grid4x4);
    Serial.print(",\"2x2\":");
    printGrid(frame.grid2x2);
    Serial.println("}}");
}
