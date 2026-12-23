// !!! DO NOT ADD #pragma once !!! //

RGB_MATRIX_EFFECT(my_raindrops)
RGB_MATRIX_EFFECT(my_rainbow_waterfall)
RGB_MATRIX_EFFECT(my_random_reactive)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// ===== 雨滴：从上往下随机单色光点 =====
static uint8_t rain_active[RGB_MATRIX_LED_COUNT];
static uint8_t rain_hue;

static bool my_raindrops(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    if (params->init) {
        memset(rain_active, 0, sizeof(rain_active));
        rain_hue = rand() % 255;
    }

    // 每帧随机选一个上方区域的 LED 作为新雨滴起点
    if (rand() % 8 == 0) {
        for (uint8_t i = led_min; i < led_max; i++) {
            if (g_led_config.point[i].y < 16 && !rain_active[i]) {
                rain_active[i] = 1;
                break;
            }
        }
    }

    // 渲染：激活的雨滴亮，其余灭
    for (uint8_t i = led_min; i < led_max; i++) {
        if (rain_active[i]) {
            rgb_matrix_set_color(i, 255, 255, 255); // 单色白，可换成 HSV
        } else {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }

    // 雨滴向下移动：每帧把激活状态向 y 更大的方向传递（简化版：随机熄灭并向下一个点亮）
    // 完整实现需要维护每个雨滴的独立状态机，这里给出核心框架
    return rgb_matrix_check_finished_leds(led_max);
}

// ===== 瀑布彩虹：从上往下彩色滚动 =====
static uint8_t waterfall_offset;

static bool my_rainbow_waterfall(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    if (params->init) {
        waterfall_offset = 0;
    }

    for (uint8_t i = led_min; i < led_max; i++) {
        uint8_t y = g_led_config.point[i].y;
        uint8_t hue = (y * 4 + waterfall_offset) % 255;
        HSV hsv = { .h = hue, .s = 255, .v = rgb_matrix_get_val() };
        RGB rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }

    waterfall_offset += 2;
    return rgb_matrix_check_finished_leds(led_max);
}

// ===== 按下随机颜色 =====
static uint8_t reactive_hue[RGB_MATRIX_LED_COUNT];
static uint8_t reactive_val[RGB_MATRIX_LED_COUNT];

static bool my_random_reactive(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    if (params->init) {
        memset(reactive_val, 0, sizeof(reactive_val));
    }

    for (uint8_t i = led_min; i < led_max; i++) {
        if (reactive_val[i] > 0) {
            HSV hsv = { .h = reactive_hue[i], .s = 255, .v = reactive_val[i] };
            RGB rgb = hsv_to_rgb(hsv);
            rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
            reactive_val[i] -= 8; // 淡出
        } else {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }

    return rgb_matrix_check_finished_leds(led_max);
}

// 按键时触发随机颜色（放在 keymap.c 的 process_record_user 里调用）
void rgb_matrix_random_keypress(uint8_t led_index) {
    reactive_hue[led_index] = rand() % 255;
    reactive_val[led_index] = 255;
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS