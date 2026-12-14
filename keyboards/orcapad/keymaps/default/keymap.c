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
#include "color.h"
#include "rgblight.h"
#include "print.h"
#include QMK_KEYBOARD_H


enum layer_names {
    _ONSHAPE_ASSEMBLY, _ONSHAPE_PART, _ONSHAPE_SKETCH, _RGB
};


enum keycodes {
    UG_HUE_CYCLE = SAFE_RANGE,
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
        LT(0, KC_NO),     KC_Y,        S(KC_T),
        S(KC_U),          S(KC_D),     C(KC_M),
        KC_J,             S(KC_M),     KC_M
    ),
    [_ONSHAPE_PART] = LAYOUT(
        LT(0, KC_NO),     A(KC_C),     KC_N,
        MEH(KC_T),        S(KC_M),     S(KC_B),
        LSA(KC_P),        LSA(KC_S),   LSA(KC_C)
    ),
    [_ONSHAPE_SKETCH] = LAYOUT(
        LT(0, KC_NO),     A(KC_P),     KC_U,
        S(KC_M),          KC_X,        A(KC_Q),
        A(KC_S),          S(KC_O),     S(KC_L)
    ),
    [_RGB] = LAYOUT (
        LT(0, KC_NO),     UG_TOGG,     UG_HUE_CYCLE,
        UG_SPDU,          UG_PREV,     UG_NEXT,
        UG_SPDD,          UG_HUED,     UG_HUEU
    )
};

//CUSTOM KEYCODES
//Define start and end layers for the layer cycle key
#define LAYER_CYCLE_START 0
#define LAYER_CYCLE_END 2

#ifdef RGBLIGHT_ENABLE
//Define var that holds the starting index for the last static color chosen
static uint8_t currentrgb_color = 0;
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

  // If console is enabled, it will print the matrix position and status of each key pressed
#ifdef CONSOLE_ENABLE
    uprintf("KL: kc: 0x%04X, col: %2u, row: %2u, pressed: %u, time: %5u, int: %u, count: %u\n", keycode, record->event.key.col, record->event.key.row, record->event.pressed, record->event.time, record->tap.interrupted, record->tap.count);
#endif

  switch (keycode) {
    case LT(0, KC_NO):
        if (!record->event.pressed) {
            return false;
        }
        if (record->tap.count && record->event.pressed) {
            uint8_t current_layer = get_highest_layer(layer_state | default_layer_state);

            if (current_layer == _RGB) {
                layer_move(LAYER_CYCLE_START);
            }
            if ((current_layer > LAYER_CYCLE_END) || (current_layer < LAYER_CYCLE_START)) {
                return false;
            }
            uint8_t next_layer = current_layer + 1;
            if ((next_layer > LAYER_CYCLE_END)) {
                next_layer = LAYER_CYCLE_START;
            }
            layer_move(next_layer);
            //default_layer_set((layer_state_t)1 << next_layer);

            /* move to layer_state_set_user() for better syncing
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
            */
            return false;
        } else if (record->event.pressed) {
            layer_move(_RGB);
            //lv_layer = 3;
            return false;
        }
    case UG_HUE_CYCLE:
        if (record->event.pressed) {
            #ifdef RGBLIGHT_ENABLE
            uint8_t colors_list[] = {HSV_WHITE, HSV_AZURE, HSV_BLUE, HSV_CYAN, HSV_TURQUOISE, HSV_TEAL, HSV_SPRINGGREEN, HSV_GREEN, HSV_CHARTREUSE, HSV_YELLOW, HSV_GOLD, HSV_GOLDENROD, HSV_ORANGE, HSV_CORAL, HSV_PINK, HSV_RED, HSV_MAGENTA, HSV_PURPLE};
            uint8_t new_color = currentrgb_color + 3;
            if (new_color > (uint8_t)sizeof(colors_list)) {
                new_color = colors_list[0];
            }

            rgblight_sethsv(colors_list[new_color], colors_list[new_color+1], colors_list[new_color+2]);
            //restore previous brightness of Status Bar because for some reason sethsv() does not only affect the effect range LEDs
            rgblight_sethsv_range(HSV_WHITE, 0, 5);

            currentrgb_color = new_color;
            #ifdef CONSOLE_ENABLE
                uprintf("New RGB color: %d\n", currentrgb_color);
            #endif
            //update lvgl var for color here
            //Is there gonna be an error cuz var types dont match.. :(
            //lv_rgb_color = (int32_t)new_color;

            return false;
            #endif
        }
    default:
        return true;
  }
}


#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD) },
    [1] = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD) },
    [2] = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD) },
    [3] = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD) }
};
#endif


#ifdef RGBLIGHT_ENABLE
//LED layers
// Light LEDs 0 to 4 green when the Onshape Part studio layer is on.
const rgblight_segment_t PROGMEM _Onshape_Part_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 5, HSV_SPRINGGREEN}       // Light 5 LEDs, starting with LED 0
);

// Light LEDs 0 to 4 green & 2-4 white when the Onshape Sketch studio layer is on.
const rgblight_segment_t PROGMEM _ONSHAPE_SKETCH_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_SPRINGGREEN},       // Light 2 LEDs, starting with LED 0
    {2, 3, HSV_WHITE}       // Light 3 LEDs, starting with LED 2
);

// Light LEDs 0 to 1 green & 2-4 bluewhen the Onshape Assembly studio layer is on.
const rgblight_segment_t PROGMEM _ONSHAPE_ASSEMBLY_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 2, HSV_SPRINGGREEN},       // Light 2 LEDs, starting with LED 0
    {2, 3, HSV_BLUE}       // Light 3 LEDs, starting with LED 2
);

// Light LEDs 0 to 4 purple when the RGB layer is on.
const rgblight_segment_t PROGMEM _RGB_INDRGB[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 5, HSV_PURPLE}       // Light 5 LEDs, starting with LED 0
);

//associated variable rgblight_layers assigned during post_init
const rgblight_segment_t* const PROGMEM rgb_indicator_layers[] = RGBLIGHT_LAYERS_LIST(
    _Onshape_Part_INDRGB,
    _ONSHAPE_SKETCH_INDRGB,
    _ONSHAPE_ASSEMBLY_INDRGB,
    _RGB_INDRGB

);
#endif


//Update LEDs & //**lvgl on layer change
layer_state_t default_layer_state_set_user(layer_state_t state) {
    #ifdef RGBLIGHT_ENABLE
    rgblight_set_layer_state(0, layer_state_cmp(state, _ONSHAPE_PART));

    //**lv_layer = 0;
    //**lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    #endif

    return state;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    #ifdef RGBLIGHT_ENABLE
    rgblight_set_layer_state(0, layer_state_cmp(state, _ONSHAPE_ASSEMBLY));
    rgblight_set_layer_state(1, layer_state_cmp(state, _ONSHAPE_PART));
    rgblight_set_layer_state(2, layer_state_cmp(state, _ONSHAPE_SKETCH));
    rgblight_set_layer_state(3, layer_state_cmp(state, _RGB));

    if (layer_state_cmp(state, _ONSHAPE_ASSEMBLY)) {
        //**lv_layer = 0;
        //**lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    } else if (layer_state_cmp(state, _ONSHAPE_PART)) {
        //**lv_layer = 1;
        //**lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    } else if (layer_state_cmp(state, _ONSHAPE_SKETCH)) {
        //**lv_layer = 2;
        //**lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    } else if (rgblight_get_layer_state(_RGB)) {
        //**lv_layer = 3;
        //**lv_event_send(live_layer, LV_EVENT_VALUE_CHANGED, NULL);
    }
    //else {
    //    rgblight_mode(RGBLIGHT_MODE_TWINKLE);
    //}
    #endif

    return state;
}

#if 0
/*
void housekeeping_task_user(void) {
    //move updating lv_rgb_color to here from custom keycode?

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
*/
#endif

void keyboard_post_init_user(void) {
  #ifdef CONSOLE_ENABLE
    // Customise these values to desired behaviour
  debug_enable=true;
  debug_matrix=true;
  //debug_keyboard=true;
  //debug_mouse=true;
  #endif

  #ifdef RGBLIGHT_ENABLE
  rgblight_layers = rgb_indicator_layers;
  rgblight_set_effect_range(5, 9);
  #endif
}
