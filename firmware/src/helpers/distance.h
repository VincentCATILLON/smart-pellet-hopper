#pragma once
#include "../config/config.h"

inline bool isValidDistance(uint16_t distance) {
    return distance != config::INVALID_DISTANCE && distance > 0;
}

