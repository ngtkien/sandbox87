// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdint.h>
#include "keycodes.h"

enum lighting_keycodes { FX_NEXT = QK_KB_0, FX_RATE };
enum effect { FX_BREATHE, FX_HEARTBEAT, FX_REACTIVE, FX_COUNT };
enum rate { FX_NORMAL, FX_FAST, FX_SLOW, FX_RATE_COUNT };

static inline uint16_t effect_duration(enum effect mode, enum rate speed) {
    static const uint16_t normal_ms[] = {4000, 2000, 800};
    uint16_t ms = normal_ms[mode];
    return speed == FX_FAST ? ms / 2 : speed == FX_SLOW ? ms * 2 : ms;
}

// Smoothstep on a 0..1024 scale. The curve has zero slope at both ends.
static inline uint16_t ease(uint32_t x) {
    return (x * x * (3072 - 2 * x)) >> 20;
}

static inline uint16_t effect_envelope(enum effect mode, uint16_t elapsed, uint16_t duration) {
    uint16_t phase = (uint32_t)elapsed * 1024 / duration;
    if (mode == FX_REACTIVE) {
        return ease(1024 - phase);
    }
    if (mode == FX_BREATHE) {
        return ease(phase < 512 ? 1024 - 2 * phase : 2 * phase - 1024);
    }
    // Two soft beats, the second quieter, followed by a pause.
    if (phase >= 384) return 0;
    uint16_t pulse = phase % 192;
    if (pulse >= 160) return 0;
    uint16_t strength = ease((pulse < 80 ? pulse : 160 - pulse) * 1024 / 80);
    return phase < 192 ? strength : strength * 2 / 3;
}
