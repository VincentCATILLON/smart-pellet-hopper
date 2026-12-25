#pragma once
#include <stdint.h>

namespace ota {
// Private identifiers for this hardware and partition layout.
constexpr uint16_t MANUFACTURER = 0xFFF1;
constexpr uint16_t IMAGE_TYPE = 0x484F;
constexpr uint32_t VERSION = 4;
constexpr uint8_t HARDWARE_VERSION = 1;
}
