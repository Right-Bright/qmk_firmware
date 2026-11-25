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
 * @file lv_conf.h
 *
 */

#ifndef LV_CONF_H
#define LV_CONF_H

//#ifdef __cplusplus
//extern "C" {
//#endif

#define LV_FONT_CUSTOM_DECLARE LV_FONT_DECLARE(lv_font_vt323_8) LV_FONT_DECLARE(lv_font_vt323_10)
#define LV_USE_FLEX 1
#define LV_COLOR_DEPTH 1
#define LV_USE_THEME_MONO 1
#define LV_DRAW_SW_SUPPORT_ARGB8888 1
#define LV_FONT_MONTSERRAT_8 1

/* LVGL 9.5
#define LV_USE_OBSERVER 1
#define LV_USE_OBJ_NAME         1
*/

//#ifdef __cplusplus
//} /* extern "C" */
//#endif

#endif /* LV_CONF_H */
