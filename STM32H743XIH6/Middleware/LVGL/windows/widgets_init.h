/*
* Copyright 2026 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef WIDGET_INIT_H
#define WIDGET_INIT_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include "gui_guider.h"

__attribute__((unused)) void kb_event_cb(lv_event_t *e);
__attribute__((unused)) void ta_event_cb(lv_event_t *e);
#if LV_USE_ANALOGCLOCK != 0
void clock_count(int *hour, int *min, int *sec);
#endif

extern lv_obj_t * menu_screen_spinbox_loc_x_kp;
void lv_menu_screen_spinbox_loc_x_kp_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_x_kp_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_x_ki;
void lv_menu_screen_spinbox_loc_x_ki_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_x_ki_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_x_kd;
void lv_menu_screen_spinbox_loc_x_kd_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_x_kd_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_x_output_limit;
void lv_menu_screen_spinbox_loc_x_output_limit_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_x_output_limit_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_x_int_limit;
void lv_menu_screen_spinbox_loc_x_int_limit_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_x_int_limit_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_y_kp;
void lv_menu_screen_spinbox_loc_y_kp_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_y_kp_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_y_ki;
void lv_menu_screen_spinbox_loc_y_ki_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_y_ki_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_y_kd;
void lv_menu_screen_spinbox_loc_y_kd_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_y_kd_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_y_output_limit;
void lv_menu_screen_spinbox_loc_y_output_limit_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_y_output_limit_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_loc_y_int_limit;
void lv_menu_screen_spinbox_loc_y_int_limit_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_loc_y_int_limit_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_location_K1;
void lv_menu_screen_spinbox_location_K1_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_location_K1_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_location_K2;
void lv_menu_screen_spinbox_location_K2_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_location_K2_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_location_theta;
void lv_menu_screen_spinbox_location_theta_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_location_theta_decrement_event_cb(lv_event_t * event);
extern lv_obj_t * menu_screen_spinbox_low_power_value;
void lv_menu_screen_spinbox_low_power_value_increment_event_cb(lv_event_t * event);
void lv_menu_screen_spinbox_low_power_value_decrement_event_cb(lv_event_t * event);


#ifdef __cplusplus
}
#endif
#endif
