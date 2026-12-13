/* Copyright 2026 Timothee Bristiel (@Right-Bright)
 *
 * This file is part of orcapad.
 *
 * orcapad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

#define HOLD_ON_OTHER_KEY_PRESS

#undef ENCODER_A_PINS
#define ENCODER_A_PINS { GP2, }
#undef ENCODER_B_PINS
#define ENCODER_B_PINS { GP1, }

#undef RGBLIGHT_LED_COUNT
#define RGBLIGHT_LED_COUNT 14
#define RGBLIGHT_LAYERS
#define RGBLIGHT_LAYERS_RETAIN_VAL
#undef RGBLIGHT_LIMIT_VAL
#define RGBLIGHT_LIMIT_VAL 100

#define RGBLIGHT_DEFAULT_MODE RGBLIGHT_MODE_STATIC_LIGHT
#define RGBLIGHT_EFFECT_BREATHING
#define RGBLIGHT_EFFECT_RAINBOW_MOOD
#define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#define RGBLIGHT_EFFECT_SNAKE
#define RGBLIGHT_EFFECT_KNIGHT
#define RGBLIGHT_EFFECT_CHRISTMAS
#define RGBLIGHT_EFFECT_STATIC_GRADIENT
#undef RGBLIGHT_EFFECT_RGB_TEST
#define RGBLIGHT_EFFECT_ALTERNATING
#define RGBLIGHT_EFFECT_TWINKLE

#undef I2C1_SCL_PIN
#define I2C1_SCL_PIN GP7
#undef I2C1_SDA_PIN
#define I2C1_SDA_PIN GP6
#undef I2C_DRIVER
#define I2C_DRIVER I2CD0
#define OLED_I2C_ADDRESS (0x3C << 1)

//to guard against lvgl re-defining it
#ifdef PRINTF_SUPPORT_LONG_LONG
#undef PRINTF_SUPPORT_LONG_LONG
#endif
