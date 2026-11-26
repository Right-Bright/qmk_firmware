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


enum layer_names {
    _ONSHAPE_ASSEMBLY, _ONSHAPE_PART, _ONSHAPE_SKETCH, _RGB
};

/*
enum keycodes {
    UG_HUE_CYCLE = SAFE_RANGE,
};
*/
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
        LT(0, KC_NO),     UG_TOGG,     LT(0, KC_NO),
        UG_SPDU,          UG_PREV,     UG_NEXT,
        UG_SPDD,          UG_SATD,     UG_SATU
    )
};

//CUSTOM KEYCODES
//Define start and end layers for the layer cycle key
#define LAYER_CYCLE_START 0
#define LAYER_CYCLE_END 2

//Define var that holds the starting index for the last static color chosen
//static uint8_t currentrgb_color = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

  // If console is enabled, it will print the matrix position and status of each key pressed
#ifdef CONSOLE_ENABLE
    uprintf("KL: kc: 0x%04X, col: %2u, row: %2u, pressed: %u, time: %5u, int: %u, count: %u\n", keycode, record->event.key.col, record->event.key.row, record->event.pressed, record->event.time, record->tap.interrupted, record->tap.count);
    uprintf("kc: %s\n", get_keycode_string(keycode));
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
    /*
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
    */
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
