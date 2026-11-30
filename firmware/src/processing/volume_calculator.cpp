#include "volume_calculator.h"
#include "../config/config.h"
#include "../helpers/distance.h"
#include "../helpers/math_utils.h"
#include <cmath>

float computeZoneVolumeMl(uint16_t distanceMm) {
    if (!isValidDistance(distanceMm)) return NAN;
    // Approximate rectilinear optical model; assumes axial depth.
    const float width = 2.0f * tanf(degreesToRadians(config::HORIZONTAL_FOV_DEG) / 2) / config::GRID_SIZE;
    const float height = 2.0f * tanf(degreesToRadians(config::VERTICAL_FOV_DEG) / 2) / config::GRID_SIZE;
    const float d = distanceMm;
    // 1 mL = 1000 mm^3.
    return width * height * d * d * d / 3000.0f;
}
