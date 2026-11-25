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
        KC_Y,   KC_Y,        S(KC_T),
        S(KC_U),          S(KC_D),     C(KC_M),
        KC_J,             S(KC_M),     KC_M
    ),
    [_ONSHAPE_PART] = LAYOUT(
        KC_Y,   A(KC_C),     KC_N,
        MEH(KC_T),        S(KC_M),     S(KC_B),
        LSA(KC_P),        LSA(KC_S),   LSA(KC_C)
    ),
    [_ONSHAPE_SKETCH] = LAYOUT(
        KC_Y,   A(KC_P),     KC_U,
        S(KC_M),          KC_X,        A(KC_Q),
        A(KC_S),          S(KC_O),     S(KC_L)
    ),
    [_RGB] = LAYOUT (
        KC_Y,   UG_TOGG,   KC_Y,
        UG_SPDU,          UG_PREV,   UG_NEXT,
        UG_SPDD,          UG_SATD,   UG_SATU
    )
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  // If console is enabled, it will print the matrix position and status of each key pressed
#ifdef CONSOLE_ENABLE
    uprintf("KL: kc: 0x%04X, col: %2u, row: %2u, pressed: %u, time: %5u, int: %u, count: %u\n", keycode, record->event.key.col, record->event.key.row, record->event.pressed, record->event.time, record->tap.interrupted, record->tap.count);
#endif
  return true;
}

void keyboard_post_init_user(void) {
  // Customise these values to desired behaviour
  debug_enable=true;
  debug_matrix=true;
  //debug_keyboard=true;
  //debug_mouse=true;
}

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [1] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [2] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [3] = { ENCODER_CCW_CW(UG_VALD, UG_VALU) }
};
#endif
