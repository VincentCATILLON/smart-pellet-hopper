#pragma once
#include "../models/sensor_frame.h"
#include "../helpers/distance.h"
#include "volume_calculator.h"

template <size_t N>
Grid<N> extractGrid(const Grid<8>& source) {
    static_assert(N >= 2 && N <= 8 && N % 2 == 0,
                  "Grid size must be 2, 4, 6 or 8");
    constexpr size_t offset = (config::GRID_SIZE - N) / 2;
    Grid<N> result{};
    for (size_t row = 0; row < N; ++row) {
        for (size_t col = 0; col < N; ++col) {
            result.raw[row][col] = source.raw[row + offset][col + offset];
        }
    }
    return result;
}

template <size_t N>
void computeGrid(Grid<N>& grid) {
    float distanceSum = 0;
    float volumeSum = 0;
    uint8_t valid = 0;
    for (const auto& row : grid.raw) {
        for (uint16_t distance : row) {
            if (!isValidDistance(distance)) continue;
            distanceSum += distance;
            volumeSum += computeZoneVolumeMl(distance);
            ++valid;
        }
    }
    grid.computed.validZones = valid;
    grid.computed.averageDistanceMm = valid ? distanceSum / valid : NAN;
    grid.computed.observedEmptyVolumeMl = valid == N * N ? volumeSum : NAN;
}

SensorFrame computeFrame(const Grid<8>& raw, uint32_t sequence);
