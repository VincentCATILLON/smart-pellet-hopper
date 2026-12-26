#pragma once
#include <stdint.h>

namespace ota {
// Private identifiers for this hardware and partition layout.
constexpr uint16_t MANUFACTURER = 0xFFF1;
constexpr uint16_t IMAGE_TYPE = 0x484F;
// Human-readable Basic cluster SWBuildID and monotonic Zigbee OTA file version.
constexpr char VERSION[] = "0.5.1";
constexpr uint32_t FILE_VERSION = 8;
static_assert(sizeof(VERSION) <= 17, "SWBuildID must fit in 16 bytes");
constexpr uint8_t HARDWARE_VERSION = 1;
}
