#include "processing/grid_processor.h"
#include <cassert>
#include <cmath>

int main() {
    Grid<8> input{};
    for (size_t r = 0; r < 8; ++r)
        for (size_t c = 0; c < 8; ++c)
            input.raw[r][c] = 100 + r * 8 + c;
    auto frame = computeFrame(input, 42);
    assert(frame.sequence == 42);
    assert(frame.grid6x6.raw[0][0] == 109);
    assert(frame.grid4x4.raw[0][0] == 118);
    assert(frame.grid2x2.raw[0][0] == 127);
    assert(frame.grid2x2.raw[1][1] == 136);
    assert(frame.grid4x4.computed.validZones == 16);
    assert(frame.grid4x4.computed.averageDistanceMm == 131.5f);
    input.raw[3][3] = config::INVALID_DISTANCE;
    frame = computeFrame(input, 43);
    assert(frame.grid2x2.computed.validZones == 3);
    assert(std::isnan(frame.grid2x2.computed.observedEmptyVolumeMl));
    for (auto& row : input.raw) row.fill(300);
    frame = computeFrame(input, 44);
    assert(std::abs(frame.grid8x8.computed.observedEmptyVolumeMl / frame.grid4x4.computed.observedEmptyVolumeMl - 4.0f) < 0.001f);
}
