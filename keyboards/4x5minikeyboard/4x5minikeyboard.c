#include QMK_KEYBOARD_H

led_config_t g_led_config = {
    {
        // Key Matrix to LED Index
        // 左半 4x5（行 0-3，列 0-4）
        { 0,  1,  2,  3,  4 },
        { 5,  6,  7,  8,  9 },
        { 10, 11, 12, 13, 14 },
        { 15, 16, NO_LED, 17, 18 },
        // 右半 4x5（行 4-7，列 0-4）
        { 19, 20, 21, 22, 23 },
        { 24, 25, 26, 27, 28 },
        { 29, 30, 31, 32, 33 },
        { 34, 35, NO_LED, 36, 37 }
    },
    {
        // LED Index to Physical Position
        // 左半
        { 0, 0 }, { 16, 0 }, { 32, 0 }, { 48, 0 }, { 64, 0 },
        { 0, 16 }, { 16, 16 }, { 32, 16 }, { 48, 16 }, { 64, 16 },
        { 0, 32 }, { 16, 32 }, { 32, 32 }, { 48, 32 }, { 64, 32 },
        { 0, 48 }, { 20, 48 }, { 44, 48 }, { 60, 48 },
        // 右半
        { 80, 0 }, { 96, 0 }, { 112, 0 }, { 128, 0 }, { 144, 0 },
        { 80, 16 }, { 96, 16 }, { 112, 16 }, { 128, 16 }, { 144, 16 },
        { 80, 32 }, { 96, 32 }, { 112, 32 }, { 128, 32 }, { 144, 32 },
        { 80, 48 }, { 100, 48 }, { 124, 48 }, { 140, 48 }
    },
    {
        // LED Index to Flag
        4, 4, 4, 4, 4,
        4, 4, 4, 4, 4,
        4, 4, 4, 4, 4,
        4, 4, 4, 4,
        4, 4, 4, 4, 4,
        4, 4, 4, 4, 4,
        4, 4, 4, 4, 4,
        4, 4, 4, 4
    }
};

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    if (layer > 0) {
        for (uint8_t i = led_min; i < led_max; i++) {
            if (g_led_config.flags[i] & LED_FLAG_KEYLIGHT) {
                switch (layer) {
                    case 1:  rgb_matrix_set_color(i, 255, 0, 0);     break; // 红
                    case 2:  rgb_matrix_set_color(i, 255, 128, 0);   break; // 橙
                    case 3:  rgb_matrix_set_color(i, 255, 255, 0);   break; // 黄
                    case 4:  rgb_matrix_set_color(i, 128, 255, 0);   break; // 黄绿
                    case 5:  rgb_matrix_set_color(i, 0, 255, 0);     break; // 绿
                    case 6:  rgb_matrix_set_color(i, 0, 255, 128);   break; // 春绿
                    case 7:  rgb_matrix_set_color(i, 0, 255, 255);   break; // 青
                    case 8:  rgb_matrix_set_color(i, 0, 128, 255);   break; // 天蓝
                    case 9:  rgb_matrix_set_color(i, 0, 0, 255);     break; // 蓝
                    case 10: rgb_matrix_set_color(i, 128, 0, 255);   break; // 靛
                    case 11: rgb_matrix_set_color(i, 255, 0, 255);   break; // 紫
                    case 12: rgb_matrix_set_color(i, 255, 0, 128);   break; // 玫红
                    default: rgb_matrix_set_color(i, 128, 128, 128); break; // 灰（13-15 层）
                }
            }
        }
    }
    return false;
}