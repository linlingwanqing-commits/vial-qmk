#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        // 左半 19 键
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,
        KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,
        MO(2),   MO(1),   KC_LALT, KC_SPC,
        // 右半 19 键
        KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,
        KC_G,    KC_H,    KC_J,    KC_K,    KC_L,
        KC_B,    KC_N,    KC_M,    KC_P,    KC_RSFT,
        KC_BSPC, KC_RGUI, MO(2),   MO(1)
    ),
    [1] = LAYOUT(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,
        KC_PGUP, KC_F5,   KC_F6,   KC_F7,   KC_F8,
        KC_PGDN, KC_F9,   KC_F10,  KC_F11,  KC_F12,
        KC_ENT,  KC_TRNS, KC_DEL,  KC_BSPC,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [2] = LAYOUT(
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,
        KC_CAPS, KC_5,    KC_6,    KC_7,    KC_8,
        KC_LSFT, KC_9,    KC_0,    KC_MINS, KC_EQL,
        KC_TRNS, KC_COMM, KC_DOT,  KC_BSLS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [3] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [4] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [5] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    )
};

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    if (layer == 0) {
        return false;
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
            uint8_t index = g_led_config.matrix_co[row][col];
            if (index == NO_LED || index < led_min || index >= led_max) {
                continue;
            }

            uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){col, row});

            // 只要是 MO(n) 形式的切层键，就把指示灯画到它对应的 LED 上
            if (IS_QK_MOMENTARY(kc)) {
                switch (layer) {
                    case 1:  rgb_matrix_set_color(index, 255, 0, 0);     break; // 红
                    case 2:  rgb_matrix_set_color(index, 255, 128, 0);   break; // 橙
                    case 3:  rgb_matrix_set_color(index, 255, 255, 0);   break; // 黄
                    case 4:  rgb_matrix_set_color(index, 128, 255, 0);   break; // 黄绿
                    case 5:  rgb_matrix_set_color(index, 0, 255, 0);     break; // 绿
                    case 6:  rgb_matrix_set_color(index, 0, 255, 128);   break; // 春绿
                    case 7:  rgb_matrix_set_color(index, 0, 255, 255);   break; // 青
                    case 8:  rgb_matrix_set_color(index, 0, 128, 255);   break; // 天蓝
                    case 9:  rgb_matrix_set_color(index, 0, 0, 255);     break; // 蓝
                    case 10: rgb_matrix_set_color(index, 128, 0, 255);   break; // 靛
                    case 11: rgb_matrix_set_color(index, 255, 0, 255);   break; // 紫
                    case 12: rgb_matrix_set_color(index, 255, 0, 128);   break; // 玫红
                    default: rgb_matrix_set_color(index, 128, 128, 128); break; // 灰
                }
            }
        }
    }

    return false;
}