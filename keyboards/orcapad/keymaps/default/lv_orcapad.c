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
#include "lvgl.h"
#include "lv_conf.h"
#include "math.h"

typedef struct {
    lv_obj_t* cont;
    lv_style_t style1;
    lv_style_t style2;
    lv_style_t style3;
    lv_style_t style4;
    int32_t int1;
    int32_t int2;
    int32_t int3;
} orcapad_custom_data;

//orca_spin animation declarations
    //orca_spin animation
LV_IMG_DECLARE(orca_spin1);
LV_IMG_DECLARE(orca_spin2);
LV_IMG_DECLARE(orca_spin3);
LV_IMG_DECLARE(orca_spin4);
LV_IMG_DECLARE(orca_spin5);
LV_IMG_DECLARE(orca_spin6);
LV_IMG_DECLARE(orca_spin7);
LV_IMG_DECLARE(orca_spin8);

//for live rgb labels
int32_t lv_sat;
int32_t lv_val;
int32_t lv_hue;
int32_t lv_spd;
//for scrollers
int32_t lv_layer;
int32_t lv_rgb_mode;
int32_t lv_rgb_color;
//true if rgb mode is static
bool lv_static_rgb = true;

//to pass cont to update live info
lv_obj_t* live_sat;
lv_obj_t* live_val;
lv_obj_t* live_hue;
lv_obj_t* live_spd;
lv_obj_t* live_layer;
lv_obj_t* live_rgb_mode;
lv_obj_t* live_rgb_color;

//adds style for a scroller button & its label
static void add_scroll_style(lv_obj_t *button, lv_obj_t *label, lv_style_t *style_button, lv_style_t *style_label, const char *text) {
    //button handling
        lv_obj_add_style(button, style_button, LV_PART_MAIN);
    //label handling
        lv_obj_add_style(label, style_label, LV_PART_MAIN);
        lv_label_set_text(label, text);
        lv_obj_center(label);
}

//manages the adding/removal of viewed child's style & flag
static void scroll_update_child(lv_obj_t * view_child, lv_obj_t * next_child, orcapad_custom_data* data) {
    //remove viewed state on old child
    lv_obj_clear_flag(view_child, LV_OBJ_FLAG_USER_1);
    lv_obj_remove_style(view_child, &data->style2, LV_PART_MAIN);
    lv_obj_remove_style(view_child, &data->style4, LV_PART_MAIN);
    lv_obj_add_style(view_child, &data->style1, LV_PART_MAIN);
    lv_obj_add_style(view_child, &data->style3, LV_PART_MAIN);
    //add viewed state to new child
    lv_obj_add_flag(next_child, LV_OBJ_FLAG_USER_1);
    lv_obj_add_style(next_child, &data->style2, LV_PART_MAIN);
    lv_obj_add_style(next_child, &data->style4, LV_PART_MAIN);
}

static int32_t content_size(lv_obj_t* cont) {
    int32_t total = (int32_t)lv_obj_get_child_cnt(cont);
    int32_t gap = lv_obj_get_style_pad_row(cont, LV_PART_MAIN);
    int32_t s = 0;
    for (int32_t i = 0; i < total; i++) {
        lv_obj_t* child = lv_obj_get_child(cont, i);
        s += lv_obj_get_height(child);
        if (i < total - 1) s += gap;
    }
    return s + lv_obj_get_style_pad_top(cont, LV_PART_MAIN) + lv_obj_get_style_pad_bottom(cont, LV_PART_MAIN);
}

//Finding index of the flagged child and scrolls to it
static int32_t wrap_scroll_find_flagged(lv_obj_t *cont, lv_obj_flag_t f ) {

    float total = (float)lv_obj_get_child_cnt(cont);
    //could be set to 0, but in case nothing flagged, ensures code can run smoothly:
    //the 0th child should never be viewed (should always be at least 1 child above the viewed)
    int32_t viewed_i = (int32_t)floor(total/2);
    for (int32_t i = 0; i < total; i++) {
        lv_obj_t* child = lv_obj_get_child(cont, i);
        //FLAG_USER_1 is applied to children in view
        if (lv_obj_has_flag(child, f)) {
            viewed_i = i;
            break;
        }
    }
        return viewed_i;
}

//Finding index of the child with the target user data
//Does not search recursively/through the cont's children's children
static int32_t find_by_data(lv_obj_t *cont, const char* target_name) {

    int32_t total = (int32_t)lv_obj_get_child_cnt(cont);
    int32_t viewed_i = 0;
    for (int32_t i = 0; i < total; i++) {
        lv_obj_t* child = lv_obj_get_child(cont, i);
        const char* child_name = (const char*)lv_obj_get_user_data(child);
        //Matches user data with target
        if (strcmp(child_name, target_name) == 0) {
            viewed_i = i;
            break;
        }
    }
        return viewed_i;
}


static void wrap_scroll_cb(lv_event_t* e) {
    static bool adjusting = false;
    if (adjusting) return;

    lv_obj_t* cont = lv_event_get_current_target(e);

    int32_t scroll = lv_obj_get_scroll_y(cont);
    int32_t view = lv_obj_get_height(cont);
    int32_t content = content_size(cont);
    int32_t last_i = (int32_t)lv_obj_get_child_cnt(cont) - 1;
    int32_t pad = lv_obj_get_style_pad_row(cont, LV_PART_MAIN);
    lv_obj_t* first = lv_obj_get_child(cont, 0);
    bool first_flagged = lv_obj_has_flag(first, LV_OBJ_FLAG_USER_1);
    lv_obj_t* last = lv_obj_get_child(cont, last_i);
    bool last_flagged = lv_obj_has_flag(last, LV_OBJ_FLAG_USER_1);

    adjusting = true;
    if ((scroll < 0) || first_flagged) {
       //reached start of scroll, move last child to front and adjust scroll position/snap to next child
       lv_obj_move_to_index(lv_obj_get_child(cont, last_i), 0);
       /*adjust scroll*/ lv_obj_scroll_to_y(cont, scroll + lv_obj_get_height(lv_obj_get_child(cont, 0)) + 2 * pad, LV_ANIM_OFF);
       lv_obj_t* viewed_child = lv_obj_get_child(cont, wrap_scroll_find_flagged(cont, LV_OBJ_FLAG_USER_1));
       lv_obj_scroll_to_view(viewed_child, LV_ANIM_ON);
    } else if ((scroll > content - view) || last_flagged) {
       //reached end of scroll, move first child to end and adjust scroll position
       lv_obj_move_to_index(lv_obj_get_child(cont, 0), last_i);
       /*adjust scroll*/lv_obj_scroll_to_y(cont, scroll - lv_obj_get_height(lv_obj_get_child(cont, last_i)) - 2 * pad, LV_ANIM_OFF);
       lv_obj_t* viewed_child = lv_obj_get_child(cont, wrap_scroll_find_flagged(cont, LV_OBJ_FLAG_USER_1));
       lv_obj_scroll_to_view(viewed_child, LV_ANIM_ON);
    }
    adjusting = false;
}

//Updates the label of the volume slider
static void slider_event_volume_cb(lv_event_t* e) {

    lv_obj_t* slider = lv_event_get_current_target(e);
    orcapad_custom_data* data = (orcapad_custom_data*)lv_event_get_user_data(e);

    static char vol_buffer[9];
    lv_snprintf(vol_buffer, sizeof(vol_buffer), "Vol: %" LV_PRId32, lv_slider_get_value(slider));
    lv_label_set_text_static(data->cont, vol_buffer);
}


static void live_sat_cb(lv_event_t* e) {

    lv_obj_t* label = lv_event_get_current_target(e);
    int32_t* sat_var = (int32_t*)lv_event_get_user_data(e);
    static char sat_buffer[8];

    lv_snprintf(sat_buffer, sizeof(sat_buffer), "Sat %" LV_PRId32, *sat_var);
    lv_label_set_text_static(label, sat_buffer);
}

static void live_val_cb(lv_event_t* e) {

    lv_obj_t* label = lv_event_get_current_target(e);
    int32_t *val_var = (int32_t*)lv_event_get_user_data(e);
    static char val_buffer[8];

    lv_snprintf(val_buffer, sizeof(val_buffer), "Val %" LV_PRId32, *val_var);
    lv_label_set_text_static(label, val_buffer);
}

static void live_hue_cb(lv_event_t* e) {
    if (lv_static_rgb) {
        lv_obj_t* label = lv_event_get_current_target(e);
        int32_t* hue_var = (int32_t*)lv_event_get_user_data(e);
        static char hue_buffer[8];

        lv_snprintf(hue_buffer, sizeof(hue_buffer), "Hue %" LV_PRId32, *hue_var);
        lv_label_set_text_static(label, hue_buffer);
    }
    else {
        return;
    }
}

static void live_spd_cb(lv_event_t* e) {
    if (!lv_static_rgb) {
            lv_obj_t* label = lv_event_get_current_target(e);
            int32_t* spd_var = (int32_t*)lv_event_get_user_data(e);
            static char spd_buffer[8];

            lv_snprintf(spd_buffer, sizeof(spd_buffer), "Spd %" LV_PRId32, *spd_var);
            lv_label_set_text_static(label, spd_buffer);
    }
    else {
        return;
    }
}


static void scroll_live_layer_cb(lv_event_t* e) {

    lv_obj_t* cont = lv_event_get_current_target(e);
    int32_t viewed_i = wrap_scroll_find_flagged(cont, LV_OBJ_FLAG_USER_1);
    lv_obj_t* view_child = lv_obj_get_child(cont, viewed_i);
    orcapad_custom_data* data = (orcapad_custom_data*)lv_event_get_user_data(e);
    int32_t layer_i = data->int1;

    int32_t next_i;

    switch (layer_i) {
    case 0:
        next_i = find_by_data(cont, "assembly_button"); break;
    case 1:
        next_i = find_by_data(cont, "part_button"); break;
    case 2:
        next_i = find_by_data(cont, "sketch_button"); break;
    case 3:
        next_i = find_by_data(cont, "rgb_button"); break;
    default:
        next_i = 0;
    }

    lv_obj_t* next_child = lv_obj_get_child(cont, next_i);
    if (next_i > (lv_obj_get_child_cnt(cont) - 1)) next_i = 0;
    scroll_update_child(view_child, next_child, data);
    lv_obj_scroll_to_view(next_child, LV_ANIM_ON);
}

static void scroll_live_rgb_mode_cb(lv_event_t* e) {

    lv_obj_t* cont = lv_event_get_current_target(e);
    int32_t viewed_i = wrap_scroll_find_flagged(cont, LV_OBJ_FLAG_USER_1);
    lv_obj_t* view_child = lv_obj_get_child(cont, viewed_i);
    orcapad_custom_data* data = (orcapad_custom_data*)lv_event_get_user_data(e);
    int32_t mode_i = data->int2;

    int32_t next_i;

    switch (mode_i) {
    case 0:
        next_i = find_by_data(cont, "static_button"); break;
    case 1:
        next_i = find_by_data(cont, "breathe_button"); break;
    case 2:
        next_i = find_by_data(cont, "mood_button"); break;
    case 3:
        next_i = find_by_data(cont, "swirl_button"); break;
    case 4:
        next_i = find_by_data(cont, "snake_button"); break;
    case 5:
        next_i = find_by_data(cont, "knight_button"); break;
    case 6:
        next_i = find_by_data(cont, "xmas_button"); break;
    case 7:
        next_i = find_by_data(cont, "grad_button"); break;
    case 8:
        next_i = find_by_data(cont, "test_button"); break;
    case 9:
        next_i = find_by_data(cont, "alt_button"); break;
    case 10:
        next_i = find_by_data(cont, "twinkle_button"); break;
    default:
        next_i = 0;
    }

    lv_obj_t* next_child = lv_obj_get_child(cont, next_i);
    if (next_i > (lv_obj_get_child_cnt(cont) - 1)) next_i = 0;
    scroll_update_child(view_child, next_child, data);
    lv_obj_scroll_to_view(next_child, LV_ANIM_ON);
}

static void scroll_live_rgb_color_cb(lv_event_t* e) {

    lv_obj_t* cont = lv_event_get_current_target(e);
    int32_t viewed_i = wrap_scroll_find_flagged(cont, LV_OBJ_FLAG_USER_1);
    lv_obj_t* view_child = lv_obj_get_child(cont, viewed_i);
    orcapad_custom_data* data = (orcapad_custom_data*)lv_event_get_user_data(e);
    int32_t color_i = data->int3;

    int32_t next_i;

    switch (color_i) {
    case 0:
        next_i = find_by_data(cont, "white_button"); break;
    case 1:
        next_i = find_by_data(cont, "azure_button"); break;
    case 2:
        next_i = find_by_data(cont, "blue_button"); break;
    case 3:
        next_i = find_by_data(cont, "cyan_button"); break;
    case 4:
        next_i = find_by_data(cont, "turquoise_button"); break;
    case 5:
        next_i = find_by_data(cont, "teal_button"); break;
    case 6:
        next_i = find_by_data(cont, "springgreen_button"); break;
    case 7:
        next_i = find_by_data(cont, "green_button"); break;
    case 8:
        next_i = find_by_data(cont, "chartreuse_button"); break;
    case 9:
        next_i = find_by_data(cont, "yellow_button"); break;
    case 10:
        next_i = find_by_data(cont, "gold_button"); break;
    case 11:
        next_i = find_by_data(cont, "goldenrod_button"); break;
    case 12:
        next_i = find_by_data(cont, "orange_button"); break;
    case 13:
        next_i = find_by_data(cont, "coral_button");  break;
    case 14:
        next_i = find_by_data(cont, "pink_button"); break;
    case 15:
        next_i = find_by_data(cont, "red_button"); break;
    case 16:
        next_i = find_by_data(cont, "magenta_button"); break;
    case 17:
        next_i = find_by_data(cont, "purple_button"); break;
    default:
        next_i = 0;
    }

    lv_obj_t* next_child = lv_obj_get_child(cont, next_i);
    if (next_i > (lv_obj_get_child_cnt(cont) - 1)) next_i = 0;
    scroll_update_child(view_child, next_child, data);
    lv_obj_scroll_to_view(next_child, LV_ANIM_ON);
}


//Updates the sizing and positioning of re-used widgets, and loads the next screen
//screen_i == 0 -> hm_screen, == 1 -> rgb_screen
static void screen_change(lv_obj_t *slider, lv_obj_t *slider_label, lv_obj_t *scroll_layers, lv_obj_t *screen, int32_t screen_i) {
    switch (screen_i) {
        case 0:
            //update layer indicator
            lv_obj_set_parent(scroll_layers, screen);
            lv_obj_set_size(scroll_layers, 48, 32);
            lv_obj_set_pos(scroll_layers, 31, 0);

            //update volume slider & its label
            lv_obj_set_parent(slider, screen);
            lv_obj_set_size(slider, 37, 6);
            lv_obj_set_pos(slider, 85, 17);
            lv_obj_set_parent(slider_label, screen);
            lv_obj_align_to(slider_label, slider, LV_ALIGN_OUT_TOP_LEFT, 0, 0);
            break;
        case 1:
            //update layer indicator
            lv_obj_set_parent(scroll_layers, screen);
            lv_obj_set_size(scroll_layers, 48, 14);
            lv_obj_set_pos(scroll_layers, 1, 1);

            //update volume slider & its label
            lv_obj_set_parent(slider, screen);
            lv_obj_set_size(slider, 40, 6);
            lv_obj_set_pos(slider, 6, 25);
            lv_obj_set_parent(slider_label, screen);
            lv_obj_align_to(slider_label, slider, LV_ALIGN_OUT_TOP_LEFT, 0, 1);
            break;
        default:
            //sets hm_screen layout
            //update layer indicator
            lv_obj_set_parent(scroll_layers, screen);
            lv_obj_set_size(scroll_layers, 48, 32);
            lv_obj_set_pos(scroll_layers, 31, 0);

            //update volume slider & its label
            lv_obj_set_parent(slider, screen);
            lv_obj_set_size(slider, 37, 6);
            lv_obj_set_pos(slider, 85, 17);
            lv_obj_set_parent(slider_label, screen);
            lv_obj_align_to(slider_label, slider, LV_ALIGN_OUT_TOP_LEFT, 0, 0);
    }

    lv_scr_load(screen);
}







void lv_orcapad(void) {
    lv_disp_t * display = lv_disp_get_default();

    lv_theme_t* th_orca = lv_theme_mono_init(display,
        true,
        &lv_font_vt323_8);
    lv_disp_set_theme(display, th_orca);

    // Create & initialize styles for the scroller container, buttons, and their labels
    // Create & initialize a subject for the volume indicator
    static lv_style_t style_test_button;
    static lv_style_t style_scroller;
    static lv_style_t style_scroller_button;
    static lv_style_t style_scroller_button_viewed;
    static lv_style_t style_label;
    static lv_style_t style_label_viewed;
    static lv_style_t style_slider_volume_track;
    static lv_style_t style_slider_volume_indicator;
    static lv_style_t style_slider_volume_knob;

    static bool inited = false;

    if(!inited) {

        lv_style_init(&style_test_button);
        lv_style_set_width(&style_test_button, 20);
        lv_style_set_height(&style_test_button, 14);

        lv_style_init(&style_scroller);
        lv_style_set_layout(&style_scroller, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_scroller, LV_FLEX_FLOW_COLUMN);
        lv_style_set_border_width(&style_scroller, 0);
        //lv_style_set_border_color(&style_scroller, color_primary);
        lv_style_set_radius(&style_scroller, 0);
        lv_style_set_pad_all(&style_scroller, 0);
        lv_style_set_pad_row(&style_scroller, 1);
        //lv_style_set_bg_color(&style_scroller, color_secondary);

        lv_style_init(&style_scroller_button);
        lv_style_set_width(&style_scroller_button, lv_pct(100));
        lv_style_set_height(&style_scroller_button, 12);
        lv_style_set_pad_all(&style_scroller_button, 0);
        lv_style_set_shadow_width(&style_scroller_button, 0);
        lv_style_set_border_width(&style_scroller_button, 1);
        //lv_style_set_border_color(&style_scroller_button, color_primary);
        //lv_style_set_bg_color(&style_scroller_button, color_secondary);
        lv_style_set_radius(&style_scroller_button, 4);

        lv_style_init(&style_scroller_button_viewed);
        lv_style_set_border_width(&style_scroller_button_viewed, 1);
        lv_style_set_transform_width(&style_scroller_button_viewed, 1);
        lv_style_set_transform_height(&style_scroller_button_viewed, 2);
        lv_style_set_radius(&style_scroller_button_viewed, 11);
        lv_style_set_bg_color(&style_scroller_button_viewed, lv_color_white());

        lv_style_init(&style_label);
        lv_style_set_translate_y(&style_label, -1);
        lv_style_set_translate_x(&style_label, 0);
        lv_style_set_pad_all(&style_label, 0);

        lv_style_init(&style_label_viewed);
        lv_style_set_text_color(&style_label_viewed, lv_color_black());
        //lv_style_set_text_font(&style_label_viewed, &lv_font_vt323_10);

        lv_style_init(&style_slider_volume_track);

        lv_style_init(&style_slider_volume_indicator);

        lv_style_init(&style_slider_volume_knob);
        lv_style_set_radius(&style_slider_volume_knob, 6);
        lv_style_set_pad_all(&style_slider_volume_knob, 1);

        /* LVGL V9.5
        lv_subject_init_int(&subject_volume, 0);
        lv_subject_set_min_value_int(&subject_volume, 0);
        lv_subject_set_max_value_int(&subject_volume, 100);

        lv_subject_init_int(&lv_subject_sat, 0);
        lv_subject_set_min_value_int(&lv_subject_sat, 0);
        lv_subject_set_max_value_int(&lv_subject_sat, 255);

        lv_subject_init_int(&lv_subject_val, 0);
        lv_subject_set_min_value_int(&lv_subject_val, 0);
        lv_subject_set_max_value_int(&lv_subject_val, 255);

        lv_subject_init_int(&lv_subject_hue, 0);
        lv_subject_set_min_value_int(&lv_subject_hue, 0);
        lv_subject_set_max_value_int(&lv_subject_hue, 255);

        lv_subject_init_int(&lv_subject_spd, 0);

        lv_subject_init_int(&lv_subject_layer, 0);

        lv_subject_init_int(&lv_subject_rgb_mode, 0);

        lv_subject_init_int(&lv_subject_rgb_color, 0);
        */

        inited = true;
    }

    //define custom data for all scroll widgets
    static orcapad_custom_data scroll;
    scroll.style1 = style_scroller_button;
    scroll.style2 = style_scroller_button_viewed;
    scroll.style3 = style_label;
    scroll.style4 = style_label_viewed;
    scroll.int1 = lv_layer;
    scroll.int2 = lv_rgb_mode;
    scroll.int3 = lv_rgb_color;

    /* hm_screen */
    lv_obj_t* hm_screen = lv_obj_create(NULL);

    // Create the layer indicator's scrollable container
    lv_obj_t* scroll_layer = lv_obj_create(hm_screen);
    lv_obj_set_size(scroll_layer, 48, 32);
    lv_obj_set_pos(scroll_layer, 31, 0);
    lv_obj_set_scrollbar_mode(scroll_layer, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_snap_y(scroll_layer, LV_SCROLL_SNAP_CENTER);
    lv_obj_add_event_cb(scroll_layer, wrap_scroll_cb, LV_EVENT_SCROLL, &scroll);
    lv_obj_add_style(scroll_layer, &style_scroller, LV_PART_MAIN);

    //layer indicator's buttons with labels
    lv_obj_t* button_assembly = lv_btn_create(scroll_layer);
    lv_obj_set_user_data(button_assembly, "assembly_button");
    lv_obj_t* label_layer_assembly = lv_label_create(button_assembly);
    add_scroll_style(button_assembly, label_layer_assembly, &style_scroller_button, &style_label, "Assembly");

    lv_obj_t* button_part = lv_btn_create(scroll_layer);
    lv_obj_set_user_data(button_part, "part_button");
    lv_obj_t* label_layer_part = lv_label_create(button_part);
    add_scroll_style(button_part, label_layer_part, &style_scroller_button, &style_label, "Part");

    lv_obj_t* button_sketch = lv_btn_create(scroll_layer);
    lv_obj_set_user_data(button_sketch, "sketch_button");
    lv_obj_t* label_layer_sketch = lv_label_create(button_sketch);
    add_scroll_style(button_sketch, label_layer_sketch, &style_scroller_button, &style_label, "Sketch");

    lv_obj_t* button_rgb = lv_btn_create(scroll_layer);
    lv_obj_set_user_data(button_rgb, "rgb_button");
    lv_obj_t* label_layer_rgb = lv_label_create(button_rgb);
    add_scroll_style(button_rgb, label_layer_rgb, &style_scroller_button, &style_label, "RGB");

    //set up live cb
    live_layer = scroll_layer;
    lv_obj_add_event_cb(live_layer, scroll_live_layer_cb, LV_EVENT_VALUE_CHANGED, &lv_layer);


    // Create the volume indictor for hm_screen
    lv_obj_t* slider_volume_indicator = lv_slider_create(hm_screen);
    lv_obj_set_pos(slider_volume_indicator, 85, 17);
    lv_obj_set_size(slider_volume_indicator, 37, 6);
    //lv_slider_bind_value(slider_volume_indicator, &subject_volume);
    lv_obj_add_style(slider_volume_indicator, &style_slider_volume_track, LV_PART_MAIN);
    lv_obj_add_style(slider_volume_indicator, &style_slider_volume_indicator, LV_PART_INDICATOR);
    lv_obj_add_style(slider_volume_indicator, &style_slider_volume_knob, LV_PART_KNOB);
    lv_obj_t* label_volume = lv_label_create(hm_screen);
    lv_obj_align_to(label_volume, slider_volume_indicator, LV_ALIGN_OUT_TOP_LEFT, 0, 0);
    //lv_label_bind_text(label_volume, &subject_volume, "Vol: %d" );
    lv_obj_add_style(label_volume, &style_label, LV_PART_MAIN);
    static orcapad_custom_data volume;
    volume.cont = label_volume;
    lv_obj_add_event_cb(slider_volume_indicator, slider_event_volume_cb, LV_EVENT_VALUE_CHANGED, &volume);
    lv_event_send(slider_volume_indicator, LV_EVENT_VALUE_CHANGED, NULL);


    /* RGB Screeen */
    lv_obj_t* rgb_screen = lv_obj_create(NULL);

    //resize & reposition scroll_layer, slider_volume_indicator & load screen with function
    //also make function to undo

    //add ifdef to each of the modes(?)
    // Create the rgb mode indicator's scrollable container
    lv_obj_t* scroll_rgb_mode = lv_obj_create(rgb_screen);
    lv_obj_set_size(scroll_rgb_mode, 40, 32);
    lv_obj_set_pos(scroll_rgb_mode, 50, 0);
    lv_obj_set_scrollbar_mode(scroll_rgb_mode, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_snap_y(scroll_rgb_mode, LV_SCROLL_SNAP_CENTER);
    lv_obj_add_event_cb(scroll_rgb_mode, wrap_scroll_cb, LV_EVENT_SCROLL, &scroll);
    lv_obj_add_style(scroll_rgb_mode, &style_scroller, LV_PART_MAIN);

    //rgb mode indicator's buttons and labels
    lv_obj_t* btn_mode_static = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_static, "static_button");
    lv_obj_t* lbl_mode_static = lv_label_create(btn_mode_static);
    add_scroll_style(btn_mode_static, lbl_mode_static, &style_scroller_button, &style_label, "Static");

    lv_obj_t* btn_mode_breathe = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_breathe, "breathe_button");
    lv_obj_t* lbl_mode_breathe = lv_label_create(btn_mode_breathe);
    add_scroll_style(btn_mode_breathe, lbl_mode_breathe, &style_scroller_button, &style_label, "Breathe");

    lv_obj_t* btn_mode_mood = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_mood, "mood_button");
    lv_obj_t* lbl_mode_mood = lv_label_create(btn_mode_mood);
    add_scroll_style(btn_mode_mood, lbl_mode_mood, &style_scroller_button, &style_label, "Mood");

    lv_obj_t* btn_mode_swirl= lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_swirl, "swirl_button");
    lv_obj_t* lbl_mode_swirl = lv_label_create(btn_mode_swirl);
    add_scroll_style(btn_mode_swirl, lbl_mode_swirl, &style_scroller_button, &style_label, "Swirl");

    lv_obj_t* btn_mode_snake = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_snake, "snake_button");
    lv_obj_t* lbl_mode_snake = lv_label_create(btn_mode_snake);
    add_scroll_style(btn_mode_snake, lbl_mode_snake, &style_scroller_button, &style_label, "Snake");

    lv_obj_t* btn_mode_knight = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_knight, "knight_button");
    lv_obj_t* lbl_mode_knight = lv_label_create(btn_mode_knight);
    add_scroll_style(btn_mode_knight, lbl_mode_knight, &style_scroller_button, &style_label, "Knight");

    lv_obj_t* btn_mode_xmas = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_xmas, "xmas_button");
    lv_obj_t* lbl_mode_xmas = lv_label_create(btn_mode_xmas);
    add_scroll_style(btn_mode_xmas, lbl_mode_xmas, &style_scroller_button, &style_label, "X-mas");

    lv_obj_t* btn_mode_grad = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_grad, "grad_button");
    lv_obj_t* lbl_mode_grad = lv_label_create(btn_mode_grad);
    add_scroll_style(btn_mode_grad, lbl_mode_grad, &style_scroller_button, &style_label, "Gradnt.");

    lv_obj_t* btn_mode_test = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_test, "test_button");
    lv_obj_t* lbl_mode_test = lv_label_create(btn_mode_test);
    add_scroll_style(btn_mode_test, lbl_mode_test, &style_scroller_button, &style_label, "Test");

    lv_obj_t* btn_mode_alt = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_alt, "alt_button");
    lv_obj_t* lbl_mode_alt = lv_label_create(btn_mode_alt);
    add_scroll_style(btn_mode_alt, lbl_mode_alt, &style_scroller_button, &style_label, "Altern.");

    lv_obj_t* btn_mode_twinkle = lv_btn_create(scroll_rgb_mode);
    lv_obj_set_user_data(btn_mode_twinkle, "twinkle_button");
    lv_obj_t* lbl_mode_twinkle = lv_label_create(btn_mode_twinkle);
    add_scroll_style(btn_mode_twinkle, lbl_mode_twinkle, &style_scroller_button, &style_label, "Twinkle");

    //set up live cb
    live_rgb_mode = scroll_rgb_mode;
    lv_obj_add_event_cb(live_rgb_mode, scroll_live_rgb_mode_cb, LV_EVENT_VALUE_CHANGED, &lv_rgb_mode);

    // Create the rgb color indicator's scrollable container
    lv_obj_t* scroll_rgb_hue = lv_obj_create(rgb_screen);
    lv_obj_set_size(scroll_rgb_hue, 40, 32);
    lv_obj_set_pos(scroll_rgb_hue, 50, 0);
    lv_obj_set_scrollbar_mode(scroll_rgb_hue, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_snap_y(scroll_rgb_hue, LV_SCROLL_SNAP_CENTER);
    lv_obj_add_event_cb(scroll_rgb_hue, wrap_scroll_cb, LV_EVENT_SCROLL, &scroll);
    lv_obj_add_style(scroll_rgb_hue, &style_scroller, LV_PART_MAIN);

    //rgb color indicator's buttons and labels
    lv_obj_t* btn_hue_azure = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_azure, "azure_button");
    lv_obj_t* lbl_hue_azure = lv_label_create(btn_hue_azure);
    add_scroll_style(btn_hue_azure, lbl_hue_azure, &style_scroller_button, &style_label, "Azure");

    lv_obj_t* btn_hue_blue = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_blue, "blue_button");
    lv_obj_t* lbl_hue_blue = lv_label_create(btn_hue_blue);
    add_scroll_style(btn_hue_blue, lbl_hue_blue, &style_scroller_button, &style_label, "Blue");

    lv_obj_t* btn_hue_chartr = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_chartr, "chartreuse_button");
    lv_obj_t* lbl_hue_chartr = lv_label_create(btn_hue_chartr);
    add_scroll_style(btn_hue_chartr, lbl_hue_chartr, &style_scroller_button, &style_label, "Chartr.");

    lv_obj_t* btn_hue_coral = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_coral, "coral_button");
    lv_obj_t* lbl_hue_coral = lv_label_create(btn_hue_coral);
    add_scroll_style(btn_hue_coral, lbl_hue_coral, &style_scroller_button, &style_label, "Coral");

    lv_obj_t* btn_hue_cyan = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_cyan, "cyan_button");
    lv_obj_t* lbl_hue_cyan = lv_label_create(btn_hue_cyan);
    add_scroll_style(btn_hue_cyan, lbl_hue_cyan, &style_scroller_button, &style_label, "Cyan");

    lv_obj_t* btn_hue_gold = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_gold, "gold_button");
    lv_obj_t* lbl_hue_gold = lv_label_create(btn_hue_gold);
    add_scroll_style(btn_hue_gold, lbl_hue_gold, &style_scroller_button, &style_label, "Gold");

    lv_obj_t* btn_hue_gldnrod = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_gldnrod, "goldenrod_button");
    lv_obj_t* lbl_hue_gldnrod = lv_label_create(btn_hue_gldnrod);
    add_scroll_style(btn_hue_gldnrod, lbl_hue_gldnrod, &style_scroller_button, &style_label, "Gldnrod");

    lv_obj_t* btn_hue_green = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_green, "green_button");
    lv_obj_t* lbl_hue_green = lv_label_create(btn_hue_green);
    add_scroll_style(btn_hue_green, lbl_hue_green, &style_scroller_button, &style_label, "Green");

    lv_obj_t* btn_hue_magenta = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_magenta, "magenta_button");
    lv_obj_t* lbl_hue_magenta = lv_label_create(btn_hue_magenta);
    add_scroll_style(btn_hue_magenta, lbl_hue_magenta, &style_scroller_button, &style_label, "Magenta");

    lv_obj_t* btn_hue_orange = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_orange, "orange_button");
    lv_obj_t* lbl_hue_orange = lv_label_create(btn_hue_orange);
    add_scroll_style(btn_hue_orange, lbl_hue_orange, &style_scroller_button, &style_label, "Orange");

    lv_obj_t* btn_hue_pink = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_pink, "pink_button");
    lv_obj_t* lbl_hue_pink = lv_label_create(btn_hue_pink);
    add_scroll_style(btn_hue_pink, lbl_hue_pink, &style_scroller_button, &style_label, "Pink");

    lv_obj_t* btn_hue_purple = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_purple, "purple_button");
    lv_obj_t* lbl_hue_purple = lv_label_create(btn_hue_purple);
    add_scroll_style(btn_hue_purple, lbl_hue_purple, &style_scroller_button, &style_label, "Purple");

    lv_obj_t* btn_hue_red = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_red, "red_button");
    lv_obj_t* lbl_hue_red = lv_label_create(btn_hue_red);
    add_scroll_style(btn_hue_red, lbl_hue_red, &style_scroller_button, &style_label, "Red");

    lv_obj_t* btn_hue_sprgrn = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_sprgrn, "springgreen_button");
    lv_obj_t* lbl_hue_sprgrn = lv_label_create(btn_hue_sprgrn);
    add_scroll_style(btn_hue_sprgrn, lbl_hue_sprgrn, &style_scroller_button, &style_label, "Sprgrn.");

    lv_obj_t* btn_hue_teal = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_teal, "teal_button");
    lv_obj_t* lbl_hue_teal = lv_label_create(btn_hue_teal);
    add_scroll_style(btn_hue_teal, lbl_hue_teal, &style_scroller_button, &style_label, "Teal");

    lv_obj_t* btn_hue_turqois = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_turqois, "turquoise_button");
    lv_obj_t* lbl_hue_turqois = lv_label_create(btn_hue_turqois);
    add_scroll_style(btn_hue_turqois, lbl_hue_turqois, &style_scroller_button, &style_label, "Turqois");

    lv_obj_t* btn_hue_white = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_white, "white_button");
    lv_obj_t* lbl_hue_white = lv_label_create(btn_hue_white);
    add_scroll_style(btn_hue_white, lbl_hue_white, &style_scroller_button, &style_label, "White");

    lv_obj_t* btn_hue_yellow = lv_btn_create(scroll_rgb_hue);
    lv_obj_set_user_data(btn_hue_yellow, "yellow_button");
    lv_obj_t* lbl_hue_yellow = lv_label_create(btn_hue_yellow);
    add_scroll_style(btn_hue_yellow, lbl_hue_yellow, &style_scroller_button, &style_label, "Yellow");

    //set up live cb
    live_rgb_color = scroll_rgb_hue;
    lv_obj_add_event_cb(live_rgb_color, scroll_live_rgb_color_cb, LV_EVENT_VALUE_CHANGED, &lv_rgb_color);


    //labels for live rgb info
    //need cb functions still
    lv_obj_t* lbl_live_sat = lv_label_create(rgb_screen);
    lv_obj_set_size(lbl_live_sat, 34, 11);
    lv_obj_set_pos(lbl_live_sat, 91, -1);
    lv_obj_add_style(lbl_live_sat, &style_label, LV_PART_MAIN);
    lv_obj_set_style_pad_all(lbl_live_sat, 0, LV_PART_MAIN);
    //set up live cb
    live_val = lbl_live_sat;
    lv_obj_add_event_cb(live_val, live_sat_cb, LV_EVENT_VALUE_CHANGED, &lv_sat);

    lv_obj_t* lbl_live_val = lv_label_create(rgb_screen);
    lv_obj_set_size(lbl_live_val, 34, 11);
    lv_obj_set_pos(lbl_live_val, 91, 9);
    lv_obj_add_style(lbl_live_val, &style_label, LV_PART_MAIN);
    lv_obj_set_style_pad_all(lbl_live_val, 0, LV_PART_MAIN);
    //set up live cb
    live_sat = lbl_live_val;
    lv_obj_add_event_cb(live_sat, live_val_cb, LV_EVENT_VALUE_CHANGED, &lv_val);

    lv_obj_t* lbl_live_extra = lv_label_create(rgb_screen);
    lv_obj_set_size(lbl_live_extra, 34, 13);
    lv_obj_set_pos(lbl_live_extra, 91, 19);
    lv_obj_add_style(lbl_live_extra, &style_label, LV_PART_MAIN);
    lv_obj_set_style_pad_all(lbl_live_extra, 0, LV_PART_MAIN);
    //set up live cb
    live_hue = lbl_live_extra;
    lv_obj_add_event_cb(live_hue, live_hue_cb, LV_EVENT_VALUE_CHANGED, &lv_hue);
    live_spd = lbl_live_extra;
    lv_obj_add_event_cb(live_spd, live_spd_cb, LV_EVENT_VALUE_CHANGED, &lv_spd);

    //orca_spin animation code
    lv_obj_t* orca_spin0 = lv_animimg_create(hm_screen);
    static const lv_img_dsc_t* orca_spin_imgs[8] = {
        &orca_spin1,
        &orca_spin2,
        &orca_spin3,
        &orca_spin4,
        &orca_spin5,
        &orca_spin6,
        &orca_spin7,
        &orca_spin8,
    };
    lv_obj_set_size(orca_spin0, 30, 32);
    lv_obj_set_pos(orca_spin0, 0, 0);
    lv_obj_set_style_pad_all(orca_spin0, 0, LV_PART_MAIN);
    lv_animimg_set_src(orca_spin0,  (lv_img_dsc_t**) orca_spin_imgs, 8);
    lv_animimg_set_duration(orca_spin0, 1000);
    lv_animimg_set_repeat_count(orca_spin0, LV_ANIM_REPEAT_INFINITE);
    lv_animimg_start(orca_spin0);

    lv_scr_load(rgb_screen);
    screen_change(slider_volume_indicator, label_volume, scroll_layer, hm_screen, 0);
}
