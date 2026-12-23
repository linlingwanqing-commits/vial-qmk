#pragma once

// ===== USB 兜底定义 =====
#define VENDOR_ID 0x6A3F
#define PRODUCT_ID 0x9C2D
#define DEVICE_VER 0x0001

// ===== Vial =====
#define VIAL_KEYBOARD_UID {0x4A, 0x5B, 0x6C, 0x7D, 0x8E, 0x9F, 0xA0, 0xB1}
#define VIAL_UNLOCK_COMBO_ROWS {0, 0}
#define VIAL_UNLOCK_COMBO_COLS {0, 1}

// ===== 动态键层数 =====
#define DYNAMIC_KEYMAP_LAYER_COUNT 16

// ===== 分体串口（全双工，GP26/GP27） =====
#define SERIAL_USART_FULL_DUPLEX
#define SERIAL_USART_TX_PIN GP26
#define SERIAL_USART_RX_PIN GP27

// ===== 左右手判定 =====
#define MASTER_LEFT

// ===== 分体层状态同步（层数指示灯需要） =====
#define SPLIT_LAYER_STATE_ENABLE

// ===== RGB Matrix 基础 =====
#define WS2812_DI_PIN GP4
#define RGB_MATRIX_LED_COUNT 38
#define RGB_MATRIX_SPLIT { 19, 19 }

// ===== RGB Matrix 特效前置宏 =====
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS
#define RGB_MATRIX_KEYPRESSES

// ===== RGB Matrix 特效（只保留你指定的六个） =====
#define ENABLE_RGB_MATRIX_CYCLE_UP_DOWN
#define ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON
#define ENABLE_RGB_MATRIX_HUE_BREATHING
#define ENABLE_RGB_MATRIX_FLOWER_BLOOMING
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE
#define ENABLE_RGB_MATRIX_STARLIGHT_DUAL_SAT