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
#include QMK_KEYBOARD_H
#include "lv_orcapad.h"

enum layer_names {
    _ONSHAPE_ASSEMBLY, _ONSHAPE_PART, _ONSHAPE_SKETCH, _RGB
};

enum keycodes {
    KC_LAYER_CYCLE = SAFE_RANGE,
    UG_HUE_CYCLE
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * ┌───┬───┬───┐
     * │   │   │   │
     * ├───┼───┼───┤
     * │   │   │   │
     * ├───┼───┼───┤
     * │   │   │   │
     * └───┴───┴───┘
     */
    [_ONSHAPE_ASSEMBLY] = LAYOUT(
        KC_LAYER_CYCLE,   KC_Y,        S(KC_T),
        S(KC_U),          S(KC_D),     C(KC_M),
        KC_J,             S(KC_M),     KC_M
    ),
    [_ONSHAPE_PART] = LAYOUT(
        KC_LAYER_CYCLE,   A(KC_C),     KC_N,
        MEH(KC_T),        S(KC_M),     S(KC_B),
        LSA(KC_P),        LSA(KC_S),   LSA(KC_C)
    ),
    [_ONSHAPE_SKETCH] = LAYOUT(
        KC_LAYER_CYCLE,   A(KC_P),     KC_U,
        S(KC_M),          KC_X,        A(KC_Q),
        A(KC_S),          S(KC_O),     S(KC_L)
    ),
    [_RGB] = LAYOUT (
        KC_LAYER_CYCLE,   UG_TOGG,   UG_HUE_CYCLE,
        UG_SPDU,          UG_PREV,   UG_NEXT,
        UG_SPDD,          UG_SATD,   UG_SATU
    )
};


//CUSTOM KEYCODES
//Define start and end layers for the layer cycle key
#define LAYER_CYCLE_START 0
#define LAYER_CYCLE_END 2

//Define var that holds the starting index for the last static color chosen
static uint8_t currentrgb_color = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case KC_LAYER_CYCLE:
        if (record->tap.count && record->event.pressed) {
            uint8_t current_layer = get_highest_layer(layer_state);
            if (current_layer > LAYER_CYCLE_END || current_layer < LAYER_CYCLE_START) {
                return false;
            }
            uint8_t next_layer = current_layer + 1;
            if (next_layer > LAYER_CYCLE_END) {
                next_layer = LAYER_CYCLE_START;
            }
            layer_move(next_layer);
            default_layer_set(next_layer);

            switch (next_layer) {
                case _ONSHAPE_ASSEMBLY:
                    lv_layer = 0; break;
                case _ONSHAPE_PART:
                    lv_layer = 1; break;
                case _ONSHAPE_SKETCH:
                    lv_layer = 2; break;
                case _RGB:
                    lv_layer = 3; break;
            }
            return false;
        } else if (record->event.pressed) {
            layer_move(_RGB);
            return false;
        }
    case UG_HUE_CYCLE:
        if (record->event.pressed) {
            uint8_t colors_list[] = {HSV_WHITE, HSV_AZURE, HSV_BLUE, HSV_CYAN, HSV_TURQUOISE, HSV_TEAL, HSV_SPRINGGREEN, HSV_GREEN, HSV_CHARTREUSE, HSV_YELLOW, HSV_GOLD, HSV_GOLDENROD, HSV_ORANGE, HSV_CORAL, HSV_PINK, HSV_RED, HSV_MAGENTA, HSV_PURPLE};
            uint8_t num_of_values = sizeof(colors_list)/sizeof(colors_list[0]);
            uint8_t new_color = currentrgb_color + 3;
            if (currentrgb_color > num_of_values) {
                new_color = colors_list[0];
            }
            rgblight_sethsv(colors_list[new_color], colors_list[new_color+1], colors_list[new_color+3]);
            currentrgb_color = new_color;
            //update lvgl var for color here
            //Is there gonna be an error cuz var types dont match.. :(
            lv_rgb_color = (int32_t)new_color;

            return false;
        }
    default:
        return true;
  }
}

void housekeeping_task_user(void) {
    //update lvgl rgb values
    lv_sat = (int32_t)rgblight_get_sat();
    lv_event_send(live_sat, LV_EVENT_VALUE_CHANGED, NULL);
    lv_val = (int32_t)rgblight_get_val();
    lv_event_send(live_val, LV_EVENT_VALUE_CHANGED, NULL);
    lv_hue = (int32_t)rgblight_get_hue();
    lv_event_send(live_hue, LV_EVENT_VALUE_CHANGED, NULL);
    lv_spd = (int32_t)rgblight_get_speed();
    lv_event_send(live_spd, LV_EVENT_VALUE_CHANGED, NULL);

    uint8_t current_mode = rgblight_get_mode();
    switch (current_mode) {
        case RGBLIGHT_MODE_STATIC_LIGHT:
            lv_rgb_mode = 0;
            lv_static_rgb = true;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_BREATHING:
            lv_rgb_mode = 1;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_RAINBOW_MOOD:
            lv_rgb_mode = 2;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_RAINBOW_SWIRL:
            lv_rgb_mode = 3;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_SNAKE:
            lv_rgb_mode = 4;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_KNIGHT:
            lv_rgb_mode = 5;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_CHRISTMAS:
            lv_rgb_mode = 6;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_STATIC_GRADIENT:
            lv_rgb_mode = 7;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        //add RGB_TEST if defined
        case RGBLIGHT_MODE_ALTERNATING:
            lv_rgb_mode = 9;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
        case RGBLIGHT_MODE_TWINKLE:
            lv_rgb_mode = 10;
            lv_static_rgb = false;
            lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);
            break;
    }


}

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [1] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [2] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [3] = { ENCODER_CCW_CW(UG_VALD, UG_VALU) }
};
#endif

#ifdef RGBLIGHT_ENABLE
//LED layers
// Light LEDs 0 to 5 green when the Onshape Part studio layer is on.
const rgblight_segment_t PROGMEM _Onshape_Part_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 5, HSV_SPRINGGREEN}       // Light 5 LEDs, starting with LED 0
);

// Light LEDs 0 to 5 green when the Onshape Part studio layer is on.
const rgblight_segment_t PROGMEM _ONSHAPE_SKETCH_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 5, HSV_SPRINGGREEN},       // Light 5 LEDs, starting with LED 0
    {2, 2, HSV_WHITE}       // Light 5 LEDs, starting with LED 0
);

// Light LEDs 0 to 5 green when the Onshape Part studio layer is on.
const rgblight_segment_t PROGMEM _ONSHAPE_ASSEMBLY_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 5, HSV_SPRINGGREEN},       // Light 5 LEDs, starting with LED 0
    {2, 2, HSV_BLUE}       // Light 5 LEDs, starting with LED 0
);

// Light LEDs 0 to 5 green when the Onshape Part studio layer is on.
const rgblight_segment_t PROGMEM _RGB_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {2, 2, HSV_SPRINGGREEN}       // Light 5 LEDs, starting with LED 0
);

const rgblight_segment_t* const PROGMEM rgb__indicator_layers[] = RGBLIGHT_LAYERS_LIST(
    _Onshape_Part_INDRGB, _ONSHAPE_SKETCH_INDRGB, _ONSHAPE_ASSEMBLY_INDRGB, _RGB_INDRGB

);

//Update LEDs & lvgl on layer change
layer_state_t default_layer_state_set_user(layer_state_t state) {
    rgblight_mode(RGBLIGHT_MODE_TWINKLE);
    rgblight_set_layer_state(0, layer_state_cmp(state, _ONSHAPE_ASSEMBLY));
    lv_layer = 0;
    lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    return state;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    if (layer_state_cmp(state, _ONSHAPE_ASSEMBLY)) {
        rgblight_set_layer_state(0, true);
        lv_layer = 0;
        lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    } else if (layer_state_cmp(state, _ONSHAPE_PART)) {
        rgblight_set_layer_state(1, true);
        lv_layer = 1;
        lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    } else if (layer_state_cmp(state, _ONSHAPE_SKETCH)) {
        rgblight_set_layer_state(2, true);
        lv_layer = 2;
        lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    } else if (rgblight_get_layer_state(_RGB)) {
        rgblight_mode(RGBLIGHT_MODE_RAINBOW_SWIRL);
        lv_layer = 3;
        lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    } else {
        rgblight_mode(RGBLIGHT_MODE_TWINKLE);
    }
    return state;
}
#endif

#ifdef OLED_ENABLE
//Quantum Painter and LVGL attach init steps
static painter_device_t display;
void keyboard_post_init_user(void) {

    display = qp_sh1106_make_i2c_device(OLED_DISPLAY_WIDTH, OLED_DISPLAY_HEIGHT, OLED_I2C_ADDRESS);         // Create the display
    qp_init(display, QP_ROTATION_0);   // Initialise the display
    if (qp_lvgl_attach(display)) {     // Attach LVGL to the display
        lv_orcapad();                     // Run LVGL specific code to draw
    }

    #ifdef RGBLIGHT_ENABLE
    rgblight_layers = rgb__indicator_layers;

    //LVGL-based updates
    rgblight_enable_noeeprom(); // enables Rgb, without saving
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    lv_rgb_mode = 0;
    lv_static_rgb = true;
    lv_event_send(live_rgb_mode, LV_EVENT_VALUE_CHANGED, NULL);

    rgblight_sethsv_noeeprom(HSV_WHITE); // sets the color to white without saving
    lv_rgb_color = 0;
    lv_event_send(live_rgb_color, LV_EVENT_VALUE_CHANGED, NULL);


    lv_sat = (int32_t)rgblight_get_sat();
    lv_event_send(live_sat, LV_EVENT_VALUE_CHANGED, NULL);
    lv_val = (int32_t)rgblight_get_val();
    lv_event_send(live_val, LV_EVENT_VALUE_CHANGED, NULL);
    lv_hue = (int32_t)rgblight_get_hue();
    lv_event_send(live_hue, LV_EVENT_VALUE_CHANGED, NULL);
    lv_spd = (int32_t)rgblight_get_speed();
    lv_event_send(live_spd, LV_EVENT_VALUE_CHANGED, NULL);
    #endif


}
#endif
