/* Copyright 2024 keymagichorse
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

/* EAVE65 单模（USB only）keymap
 *
 * 布局与双模的 keymaps/vial 完全一致，但**不引用任何无线栈**
 * （bhq_common / wireless / transport / report_buffer / battery 全部不编进来）。
 * 由 keymaps/single/rules.mk 里的 BLUETOOTH_ENABLE=no + BLUETOOTH_DRIVER= 保证。
 *
 * 与双模版的差异仅三处：
 *   1. 没有 process_record_bhq()（无线键码处理）；
 *   2. 没有 wireless_ble_hanlde_kb / wireless_rf24g_hanlde_kb 两个蓝牙灯效回调；
 *   3. housekeeping 里不再用 transport_get()/wireless_get()/usb_power_connected()，
 *      直接按 USB 常连处理（caps lock 指示灯照常）。
 */
#include QMK_KEYBOARD_H
#include "config.h"
#include "via.h"
#if defined(RGBLIGHT_WS2812)
#    include "ws2812.h"
#endif

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // clang-format off
    [0] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSLS, KC_BSPC, KC_GRV,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_ENT,  KC_BSLS, KC_PGUP,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_BSLS, KC_ENT,           KC_PGDN,
        KC_LSFT, KC_BSLS, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,          KC_UP,   KC_DEL,
        KC_LCTL, KC_LGUI, KC_LALT,                            KC_SPC,                                      KC_RCTL, MO(1),   KC_LEFT, KC_DOWN, KC_RGHT
      ),

    [1] = LAYOUT(
        KC_GRV , KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______,
        _______, _______, _______,                            _______,                                     _______, _______, _______, _______, _______
      ),
    [2] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______,
        _______, _______, _______,                            _______,                                     _______, _______, _______, _______, _______
      ),
    [3] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______, _______,
        _______, _______, _______,                            _______,                                     _______, _______, _______, _______, _______
      )

    // clang-format on
};

#ifdef RGBLIGHT_ENABLE

static led_t kb_led_state = {0};

/* 单颗 WS2812：只用一层做 caps lock 指示 */
const rgblight_segment_t PROGMEM caps_lock_seg[] = RGBLIGHT_LAYER_SEGMENTS({0, 1, HSV_PURPLE});
const rgblight_segment_t *const PROGMEM single_rgb_layers[] = RGBLIGHT_LAYERS_LIST(caps_lock_seg);

/* 2812 电源开关（与原 keymap 相同的极性处理） */
static void ws2812_set_power(uint8_t on) {
    gpio_set_pin_output(WS2812_POWER_PIN);
    if (on) {
#if WS2812_POWER_ON_LEVEL == 0
        gpio_write_pin_low(WS2812_POWER_PIN);
#else
        gpio_write_pin_high(WS2812_POWER_PIN);
#endif
    } else {
#if WS2812_POWER_ON_LEVEL == 0
        gpio_write_pin_high(WS2812_POWER_PIN);
#else
        gpio_write_pin_low(WS2812_POWER_PIN);
#endif
    }
}

bool led_update_user(led_t led_state) {
    kb_led_state = led_state;
    return true;
}

void keyboard_post_init_user(void) {
    ws2812_init();
    ws2812_set_power(1);

    rgblight_disable();
    rgblight_layers = single_rgb_layers; /* 层灯光赋值 */
}

void housekeeping_task_user(void) {
    static uint32_t kb_led_cut = 0;

    /* 单模只有 USB，链路恒在：直接刷新 caps lock 指示 */
    if (timer_elapsed32(kb_led_cut) > 500) {
        kb_led_cut = timer_read32();
        rgblight_set_layer_state(0, kb_led_state.caps_lock);
    }
}

#endif /* RGBLIGHT_ENABLE */
