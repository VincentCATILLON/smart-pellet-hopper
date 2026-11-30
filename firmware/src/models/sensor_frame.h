#pragma once
#include "grid.h"
#include "../config/config.h"

struct SensorFrame {
    uint32_t sequence = 0;
    bool simulation = config::SIMULATION_MODE;
    Grid<8> grid8x8;
    Grid<6> grid6x6;
    Grid<4> grid4x4;
    Grid<2> grid2x2;
};

