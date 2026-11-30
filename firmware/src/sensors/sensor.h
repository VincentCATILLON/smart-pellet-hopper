#pragma once
#include "../models/grid.h"

class Sensor {
public:
    virtual ~Sensor() = default;
    virtual bool begin() = 0;
    virtual bool isReady() = 0;
    virtual Grid<8> read() = 0;
};
