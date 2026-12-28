// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#include "via.h"
#include "eeprom_driver.h"
#include "quantum.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_all(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_BSPC,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_PGUP,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,          KC_ENT,  KC_PGDN,
        KC_LSFT,          KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,   MO(1),
        KC_LCTL, KC_LGUI, KC_LALT,                            KC_SPC,                    KC_RALT, KC_RCTL,          KC_LEFT, KC_DOWN, KC_RGHT
    ),
    [1] = LAYOUT_all(
        KC_GRV,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_DEL,  _______,
        _______, _______, _______, _______, _______, _______, KC_INS,  _______, _______, _______, _______, KC_PSCR, KC_SCRL, KC_PAUS, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______,
        _______,          _______, _______, _______, _______, _______, _______, KC_MUTE, KC_VOLD, KC_VOLU, _______, _______, _______, _______,
        _______, _______, _______,                            _______,                   _______, _______,          _______, _______, _______
    )
};

// #ifdef RGB_ENABLE
enum via_indicator_value {
    id_rgb_badge = 1,
    id_rgb_underglow,
    id_rgb_caps_lock,
    id_rgb_badge_color,
    id_rgb_caps_lock_color
};

typedef struct {
    uint8_t badge;
    bool underglow;
    uint8_t caps_lock;
    HSV badge_color;
    HSV caps_lock_color;
} via_config;

via_config g_config = {
    .badge = 1,
    .underglow = 1,
    .caps_lock = 1,
    .badge_color = {128, 0, 255},
    .caps_lock_color = {128, 0, 255}
};

void indicator_config_set_value( uint8_t *data );
void indicator_config_get_value( uint8_t *data );

void indicator_config_load(void) {
    eeprom_read_block(&g_config, ((void*)VIA_EEPROM_CUSTOM_CONFIG_ADDR), VIA_EEPROM_CUSTOM_CONFIG_SIZE);
}

void indicator_config_save(void) {
    eeprom_update_block(&g_config, ((void*)VIA_EEPROM_CUSTOM_CONFIG_ADDR), VIA_EEPROM_CUSTOM_CONFIG_SIZE);
}

void via_init_kb(void) {
    if (via_eeprom_is_valid()) {
        indicator_config_load();
    } else {
        indicator_config_save();
    }
}

void via_custom_value_command_kb(uint8_t *data, uint8_t length) {
    // data = [ command_id, channel_id, value_id, value_data ]
    uint8_t *command_id        = &(data[0]);
    uint8_t *channel_id        = &(data[1]);
    uint8_t *value_id_and_data = &(data[2]);

    if (*channel_id == id_custom_channel) {
        switch (*command_id) {
            case id_custom_set_value:
                indicator_config_set_value(value_id_and_data);
                break;
            case id_custom_get_value:
                indicator_config_get_value(value_id_and_data);
                break;
            case id_custom_save:
                indicator_config_save();
                break;
            default:
                // Unhandled message.
                *command_id = id_unhandled;
                break;
        }
        return;
    }

    // Return the unhandled state
    *command_id = id_unhandled;

    // DO NOT call raw_hid_send(data,length) here, let caller do this
}

void indicator_config_set_value(uint8_t* data) {
    // data = [ value_id, value_data ]
    uint8_t* value_id   = &(data[0]);
    uint8_t* value_data = &(data[1]);
    switch (*value_id) {
        case id_rgb_badge:
            g_config.badge = *value_data;
            break;
        case id_rgb_underglow:
            g_config.underglow = *value_data;
            break;
        case id_rgb_caps_lock:
            g_config.caps_lock = *value_data;
            break;
        case id_rgb_badge_color:
            g_config.badge_color.h = value_data[0];
            g_config.badge_color.s = value_data[1];
            break;
        case id_rgb_caps_lock_color:
            g_config.caps_lock_color.h = value_data[0];
            g_config.caps_lock_color.s = value_data[1];
            break;
    }
}

void indicator_config_get_value(uint8_t* data) {
    // data = [ value_id, value_data ]
    uint8_t* value_id   = &(data[0]);
    uint8_t* value_data = &(data[1]);
    switch (*value_id) {
        case id_rgb_badge:
            *value_data = g_config.badge;
            break;
        case id_rgb_underglow:
            *value_data = g_config.underglow;
            break;
        case id_rgb_caps_lock:
            *value_data = g_config.caps_lock;
            break;
        case id_rgb_badge_color:
            value_data[0] = g_config.badge_color.h;
            value_data[1] = g_config.badge_color.s;
            break;
        case id_rgb_caps_lock_color:
            value_data[0] = g_config.caps_lock_color.h;
            value_data[1] = g_config.caps_lock_color.s;
            break;
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    led_t keyboard_state = host_keyboard_led_state();

    if (!g_config.underglow) {
        RGB_MATRIX_INDICATOR_SET_COLOR( 1, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 2, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 3, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 4, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 5, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 6, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 7, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 8, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR( 9, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(10, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(11, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(12, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(14, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(15, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(16, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(17, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(18, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(19, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(20, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(21, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(22, 0, 0, 0);
        RGB_MATRIX_INDICATOR_SET_COLOR(23, 0, 0, 0);
    }

    if (g_config.badge == 0) {
        RGB_MATRIX_INDICATOR_SET_COLOR(13, 0, 0, 0);
    } else if (g_config.badge == 2) {
        RGB rgb = hsv_to_rgb(g_config.badge_color);
        RGB_MATRIX_INDICATOR_SET_COLOR(13, rgb.r, rgb.g, rgb.b);
    }

    if (g_config.caps_lock == 0) {
        RGB_MATRIX_INDICATOR_SET_COLOR(0, 0, 0, 0);
    } else if (g_config.caps_lock == 1) {
        if (!keyboard_state.caps_lock) {
            RGB_MATRIX_INDICATOR_SET_COLOR(0, 0, 0, 0);
        }
    } else if (g_config.caps_lock == 2) {
        if (keyboard_state.caps_lock) {
            RGB rgb = hsv_to_rgb(g_config.caps_lock_color);
            RGB_MATRIX_INDICATOR_SET_COLOR(0, rgb.r, rgb.g, rgb.b);
        } else {
            RGB_MATRIX_INDICATOR_SET_COLOR(0, 0, 0, 0);
        }
    }

    return true;
}

// #endif
