#include "grid_processor.h"

SensorFrame computeFrame(const Grid<8>& raw, uint32_t sequence) {
    SensorFrame frame{};
    frame.sequence = sequence;
    frame.grid8x8 = extractGrid<8>(raw);
    frame.grid6x6 = extractGrid<6>(raw);
    frame.grid4x4 = extractGrid<4>(raw);
    frame.grid2x2 = extractGrid<2>(raw);
    computeGrid(frame.grid8x8);
    computeGrid(frame.grid6x6);
    computeGrid(frame.grid4x4);
    computeGrid(frame.grid2x2);
    return frame;
}
