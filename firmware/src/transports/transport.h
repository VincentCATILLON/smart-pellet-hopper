#pragma once
#include "../models/sensor_frame.h"

class Transport {
public:
    virtual ~Transport() = default;
    virtual bool begin() = 0;
    virtual bool isConnected() = 0;
    virtual void publish(const SensorFrame& frame) = 0;
};
