#include QMK_KEYBOARD_H

static uint8_t reactive_hue[RGB_MATRIX_LED_COUNT];
static uint8_t reactive_val[RGB_MATRIX_LED_COUNT];

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_ESC,  KC_Q,    KC_W,    KC_E,    KC_R,
        KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,
        KC_ENT,  MO(1), KC_LALT, KC_SPC,
        KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,
        KC_G,    KC_H,    KC_J,    KC_K,    KC_L,
        KC_B,    KC_N,    KC_M,    KC_P,    KC_RSFT,
        KC_BSPC, KC_RALT, MO(1),   KC_DEL
    ),
    [1] = LAYOUT(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),
    // [2] 到 [15] 全部用 KC_TRNS 填充，和之前一样
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        uint8_t led_index = g_led_config.matrix_co[record->event.key.row][record->event.key.col];
        if (led_index != NO_LED) {
            reactive_hue[led_index] = rand() % 255;
            reactive_val[led_index] = 255;
        }
    }
    return true;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    // 层数指示灯：layer > 0 时全键盘变色
    if (layer > 0) {
        for (uint8_t i = led_min; i < led_max; i++) {
            if (g_led_config.flags[i] & LED_FLAG_KEYLIGHT) {
                switch (layer) {
                    case 1:  rgb_matrix_set_color(i, 255, 0, 0);     break;
                    case 2:  rgb_matrix_set_color(i, 255, 128, 0);   break;
                    case 3:  rgb_matrix_set_color(i, 255, 255, 0);   break;
                    case 4:  rgb_matrix_set_color(i, 128, 255, 0);   break;
                    case 5:  rgb_matrix_set_color(i, 0, 255, 0);     break;
                    case 6:  rgb_matrix_set_color(i, 0, 255, 128);   break;
                    case 7:  rgb_matrix_set_color(i, 0, 255, 255);   break;
                    case 8:  rgb_matrix_set_color(i, 0, 128, 255);   break;
                    case 9:  rgb_matrix_set_color(i, 0, 0, 255);     break;
                    case 10: rgb_matrix_set_color(i, 128, 0, 255);   break;
                    case 11: rgb_matrix_set_color(i, 255, 0, 255);   break;
                    case 12: rgb_matrix_set_color(i, 255, 0, 128);   break;
                    default: rgb_matrix_set_color(i, 128, 128, 128); break;
                }
            }
        }
        return false;
    }

    // 基础层：按键随机颜色淡出
    for (uint8_t i = led_min; i < led_max; i++) {
        if (reactive_val[i] > 0) {
            HSV hsv = { .h = reactive_hue[i], .s = 255, .v = reactive_val[i] };
            RGB rgb = hsv_to_rgb(hsv);
            rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
            reactive_val[i] -= 8;
        }
    }
    return false;
}