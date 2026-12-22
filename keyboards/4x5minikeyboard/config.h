#pragma once

// ===== USB 兜底定义（keyboard.json 里已有 usb 段时通常不需要，保留无害） =====
#define VENDOR_ID 0x6A3F
#define PRODUCT_ID 0x9C2D
#define DEVICE_VER 0x0001

// ===== Vial =====
#define VIAL_KEYBOARD_UID {0x4A, 0x5B, 0x6C, 0x7D, 0x8E, 0x9F, 0xA0, 0xB1}
#define VIAL_UNLOCK_COMBO_ROWS {0, 0}
#define VIAL_UNLOCK_COMBO_COLS {0, 1}

// ===== 分体串口（全双工，GP26/GP27） =====
#define SERIAL_USART_FULL_DUPLEX
#define SERIAL_USART_TX_PIN GP26
#define SERIAL_USART_RX_PIN GP27

// ===== 左右手判定 =====
#define MASTER_LEFT

// ===== RGB Matrix 基础 =====
#define WS2812_DI_PIN GP4
#define RGB_MATRIX_LED_COUNT 38
#define RGB_MATRIX_SPLIT { 19, 19 }

// ===== RGB Matrix 特效前置宏 =====
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS
#define RGB_MATRIX_KEYPRESSES

// 开启 RGB Matrix 特效
#define ENABLE_RGB_MATRIX_BREATHING           // 呼吸
#define ENABLE_RGB_MATRIX_CYCLE_ALL           // 全键盘彩虹渐变
#define ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT    // 左右滚动彩虹
#define ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON // 彩虹箭头滚动
#define ENABLE_RGB_MATRIX_CYCLE_SPIRAL        // 螺旋
#define ENABLE_RGB_MATRIX_DUAL_BEACON         // 双信标
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE // 按键触发单色脉冲

#define DYNAMIC_KEYMAP_LAYER_COUNT 16