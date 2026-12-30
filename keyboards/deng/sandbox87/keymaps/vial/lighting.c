// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H
#include "lighting.h"
#include <hal.h>

// PB5 = TIM3_CH2 on AF2. ChibiOS numbers PWM channels from zero.
enum { LED_CHANNEL = 1, PWM_PERIOD_TICKS = 1000, FRAME_MS = 8 };
static const PWMConfig pwm_config = {
    .frequency = 1000000,
    .period    = PWM_PERIOD_TICKS,
    .channels  = {[LED_CHANNEL] = {.mode = PWM_OUTPUT_ACTIVE_HIGH}},
};

static enum effect mode;
static enum rate   speed;
static uint16_t    peak;
static uint16_t    elapsed;
static uint16_t    last_frame;

void backlight_init_ports(void) {
    uint32_t saved = eeconfig_read_user();
    if (saved < FX_COUNT * FX_RATE_COUNT) {
        mode  = saved % FX_COUNT;
        speed = saved / FX_COUNT;
    }
    pwmStart(&PWMD3, &pwm_config);
    palSetLineMode(BACKLIGHT_PIN, PAL_MODE_ALTERNATE(2));
}

static void render(uint16_t duration) {
    uint16_t duty = peak;
    if (peak && is_backlight_breathing()) {
        uint32_t intensity = effect_envelope(mode, elapsed, duration);
        duty = (peak * intensity * intensity + (1u << 19)) >> 20;
    }
    pwmEnableChannel(&PWMD3, LED_CHANNEL, duty);
}

static void restart_effect(void) {
    elapsed    = 0;
    last_frame = timer_read();
    render(effect_duration(mode, speed));
}

void backlight_set(uint8_t level) {
    // Keep QMK's saved level as the peak; animation frames never write EEPROM.
    peak = PWM_PERIOD_TICKS * level * level / (BACKLIGHT_LEVELS * BACKLIGHT_LEVELS);
    restart_effect();
}

// Vial exposes a single animation switch, shared with QMK's BL_BRTG key.
void breathing_enable(void)  { restart_effect(); }
void breathing_disable(void) { restart_effect(); }
bool is_breathing(void)      { return is_backlight_breathing(); }

void backlight_task(void) {
    if (!peak || !is_backlight_breathing()) return;
    uint16_t duration = effect_duration(mode, speed);
    if (mode == FX_REACTIVE && elapsed == duration) return;

    uint16_t now = timer_read();
    uint16_t delta = TIMER_DIFF_16(now, last_frame);
    if (delta < FRAME_MS) return;
    last_frame = now;
    uint32_t next = (uint32_t)elapsed + delta;
    if (next >= duration) {
        next = mode == FX_REACTIVE ? duration : next % duration;
    }
    elapsed = next;
    render(duration);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) return true;

    if (keycode == FX_NEXT || keycode == FX_RATE) {
        if (keycode == FX_RATE) {
            speed = (speed + 1) % FX_RATE_COUNT;
        } else {
            if (!get_backlight_level()) backlight_level(BACKLIGHT_LEVELS);
            else backlight_enable();
            if (!is_backlight_breathing()) {
                mode = FX_BREATHE;
                backlight_enable_breathing();
            } else if (mode == FX_REACTIVE) {
                backlight_disable_breathing();
                return false;
            } else {
                mode++;
            }
        }
        eeconfig_update_user(speed * FX_COUNT + mode);
        restart_effect();
        return false;
    }

    // BL_STEP wraps to level zero, which QMK's toggle alone cannot light.
    if (keycode == BL_TOGG && !get_backlight_level()) {
        backlight_level(BACKLIGHT_LEVELS);
        return false;
    }
    if (peak && mode == FX_REACTIVE && is_backlight_breathing()) restart_effect();
    return true;
}
