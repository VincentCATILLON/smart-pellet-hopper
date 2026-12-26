#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

struct GridComputed {
    float averageDistanceMm = NAN;
    float observedEmptyVolumeMl = NAN;
    uint8_t validZones = 0;
};

template <size_t N>
struct Grid {
    std::array<std::array<uint16_t, N>, N> raw{};
    GridComputed computed{};
};

