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
/**
 * @file lv_orcapad.h
 *
 */
#ifndef LV_ORCAPAD_H
#define LV_ORCAPAD_H

#include "lvgl.h"

//#ifdef __cplusplus
//extern "C" {
//#endif

/*LVGL global vars*/
// for live rgb labels
extern int32_t lv_sat;
extern int32_t lv_val;
extern int32_t lv_hue;
extern int32_t lv_spd;
//for scrollers
extern int32_t lv_layer;
extern int32_t lv_rgb_mode;
extern int32_t lv_rgb_color;
// true if rgb mode is static
extern bool lv_static_rgb;

//to pass cont to update live info
extern lv_obj_t* live_sat;
extern lv_obj_t* live_val;
extern lv_obj_t* live_hue;
extern lv_obj_t* live_spd;
extern lv_obj_t* live_layer;
extern lv_obj_t* live_rgb_mode;
extern lv_obj_t* live_rgb_color;

//main LVGL function
extern void lv_orcapad(void);

//#ifdef __cplusplus
//} /* extern "C" */
//#endif

#endif /* LV_ORCAPAD_H */
