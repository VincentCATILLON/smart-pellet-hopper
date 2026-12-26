#include <cassert>
#include "processing/distance_debounce.h"

int main() {
    DistanceDebounce filter;
    uint32_t now = 0;
    auto sample = [&](float mm) {
        now += 5000;
        return filter.observe(mm, now);
    };
    auto hold = [&](float mm, int samples) {
        for (int i = 0; i < samples; ++i) assert(!sample(mm));
    };

    assert(!sample(NAN));
    assert(sample(419.25f) == 419.25f);
    // Replay the 417-421 mm range for fifteen minutes.
    for (int i = 0; i < 180; ++i) assert(!sample(417 + i % 5));
    // A full centimeter of variation is ignored, even when sustained.
    hold(429, 62);
    hold(409, 62);
    // Lid open for four minutes, then closed without refilling.
    hold(1400, 48);
    hold(419, 80);
    // A refill must wait five minutes from the last large movement.
    hold(1400, 48);
    for (int i = 0; i < 60; ++i) assert(!sample(148 + i % 5));
    assert(sample(150) == 150);
    hold(150, 150);
    // A slow drift outside the window restarts the timer.
    for (int i = 0; i < 90; ++i) assert(!sample(250 + i / 4));
    hold(200, 60);
    assert(sample(200) == 200);
    // No evidence of stability across missing samples or invalid frames.
    hold(211, 59);
    assert(!sample(NAN));
    hold(211, 59);
    now += 300000;
    hold(211, 60);
    assert(sample(211) == 211);
    hold(230, 59);
    filter.cancel();
    hold(230, 60);
    assert(sample(230) == 230);
    // millis() wraps during the confirmation window.
    now = UINT32_MAX - 100000;
    hold(241, 60);
    assert(sample(241) == 241);
}
