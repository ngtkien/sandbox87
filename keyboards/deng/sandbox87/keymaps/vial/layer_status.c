// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H
#include "usb_main.h"

// Keep Vial's raw HID request/response channel private to the configurator.
extern usb_endpoint_in_t usb_endpoints_in[USB_ENDPOINT_IN_COUNT];

void housekeeping_task_user(void) {
    static uint16_t last_check, last_report;
    static uint8_t report[CONSOLE_EPSIZE] = {'S', 'B', '8', '7', 1, UINT8_MAX};

    uint16_t now = timer_read();
    if (TIMER_DIFF_16(now, last_check) < 16) return;
    last_check = now;

    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    if (layer == report[5] && TIMER_DIFF_16(now, last_report) < 1000) return;

    // Never wait for a host to poll the endpoint (e.g. during boot or suspend).
    if (usb_device_state_get_configure_state() != USB_DEVICE_STATE_CONFIGURED) return;
    usb_endpoint_in_t *endpoint = &usb_endpoints_in[USB_ENDPOINT_IN_CONSOLE];
    if (!usb_endpoint_in_is_inactive(endpoint)) return;

    report[5] = layer;
    if (usb_endpoint_in_send(endpoint, report, sizeof(report), TIME_IMMEDIATE, false)) {
        last_report = now;
    }
}
