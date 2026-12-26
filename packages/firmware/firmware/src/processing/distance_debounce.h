#pragma once
#include <cmath>
#include <cstdint>
#include <optional>
#include "../config/config.h"

// Only confirmed levels may reach the Zigbee attribute, including manual reads.
class DistanceDebounce {
public:
    void cancel() { count = 0; }

    std::optional<float> observe(float mm, uint32_t now) {
        if (!std::isfinite(mm) || mm <= 0) {
            cancel();
            return std::nullopt;
        }
        if (!confirmed) {
            confirmed = mm;
            return mm;
        }

        // Compare whole millimeters, as exposed by Zigbee2MQTT.
        const float value = std::floor(mm);
        const float delta = std::abs(value - std::floor(*confirmed));
        if (delta <= config::DISTANCE_TOLERANCE_MM) {
            cancel();
            return std::nullopt;
        }

        // Bound the entire window, not just consecutive changes. A slowly
        // moving lid must not look stable. Gaps cannot prove stability.
        if (!count || now - lastSample > 2 * config::SAMPLE_INTERVAL_MS ||
            value > low + config::DISTANCE_TOLERANCE_MM ||
            value < high - config::DISTANCE_TOLERANCE_MM) {
            low = high = value;
            started = now;
            sum = 0;
            count = 0;
        }
        lastSample = now;
        if (value < low) low = value;
        if (value > high) high = value;
        sum += mm;
        ++count;
        if (now - started < config::CHANGE_DEBOUNCE_MS) return std::nullopt;

        confirmed = static_cast<float>(sum / count);
        cancel();
        return confirmed;
    }

private:
    std::optional<float> confirmed;
    float low = 0, high = 0;
    double sum = 0;
    uint32_t count = 0, started = 0, lastSample = 0;
};
