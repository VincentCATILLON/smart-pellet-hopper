#include "processing/volume_calculator.h"
#include "config/config.h"
#include <cassert>
#include <cmath>
int main() {
    assert(std::isnan(computeZoneVolumeMl(0)));
    assert(std::isnan(computeZoneVolumeMl(config::INVALID_DISTANCE)));
    assert(std::abs(computeZoneVolumeMl(200)/computeZoneVolumeMl(100)-8.0f)<0.001f);
    const float expected = std::pow(2*std::tan(3.141592653589793/8)/8,2)*300.0*300*300/3000;
    assert(std::abs(computeZoneVolumeMl(300)-expected)<0.001f);
}
