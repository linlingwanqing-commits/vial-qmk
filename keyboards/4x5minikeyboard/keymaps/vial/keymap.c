#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        // 左半 19 键
        KC_ESC,  KC_Q,    KC_W,    KC_E,    KC_R,
        KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,
        KC_ENT,  MO(1), KC_LALT, KC_SPC,
        // 右半 19 键
        KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,
        KC_G,    KC_H,    KC_J,    KC_K,    KC_L,
        KC_B,    KC_N,    KC_M,    KC_P,    KC_RSFT,
        KC_BSPC, KC_RALT, MO(1), KC_DEL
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
    
};
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        uint8_t led_index = g_led_config.matrix_co[record->event.key.row][record->event.key.col];
        if (led_index != NO_LED) {
            rgb_matrix_random_keypress(led_index);
        }
    }
    return true;
}