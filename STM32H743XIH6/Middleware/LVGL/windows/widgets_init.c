/*
* Copyright 2026 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include "gui_guider.h"
#include "widgets_init.h"
#include <stdlib.h>


__attribute__((unused)) void kb_event_cb (lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *kb = lv_event_get_target(e);
    if(code == LV_EVENT_READY || code == LV_EVENT_CANCEL){
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
}

__attribute__((unused)) void ta_event_cb (lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
#if LV_USE_KEYBOARD || LV_USE_ZH_KEYBOARD
    lv_obj_t *ta = lv_event_get_target(e);
#endif
    lv_obj_t *kb = lv_event_get_user_data(e);
    if (code == LV_EVENT_FOCUSED || code == LV_EVENT_CLICKED)
    {
#if LV_USE_ZH_KEYBOARD != 0
        lv_zh_keyboard_set_textarea(kb, ta);
#endif
#if LV_USE_KEYBOARD != 0
        lv_keyboard_set_textarea(kb, ta);
#endif
        lv_obj_move_foreground(kb);
        lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
    if (code == LV_EVENT_CANCEL || code == LV_EVENT_DEFOCUSED)
    {

#if LV_USE_ZH_KEYBOARD != 0
        lv_zh_keyboard_set_textarea(kb, ta);
#endif
#if LV_USE_KEYBOARD != 0
        lv_keyboard_set_textarea(kb, ta);
#endif
        lv_obj_move_background(kb);
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
}

#if LV_USE_ANALOGCLOCK != 0
void clock_count(int *hour, int *min, int *sec)
{
    (*sec)++;
    if(*sec == 60)
    {
        *sec = 0;
        (*min)++;
    }
    if(*min == 60)
    {
        *min = 0;
        if(*hour < 12)
        {
            (*hour)++;
        } else {
            (*hour)++;
            *hour = *hour %12;
        }
    }
}
#endif

void lv_menu_screen_spinbox_motor_kp_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_motor_kp);
	}
}
void lv_menu_screen_spinbox_motor_kp_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_motor_kp);
	}
}
void lv_menu_screen_spinbox_motor_ki_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_motor_ki);
	}
}
void lv_menu_screen_spinbox_motor_ki_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_motor_ki);
	}
}
void lv_menu_screen_spinbox_motor_kd_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_motor_kd);
	}
}
void lv_menu_screen_spinbox_motor_kd_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_motor_kd);
	}
}
void lv_menu_screen_spinbox_motor_output_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_motor_output_limit);
	}
}
void lv_menu_screen_spinbox_motor_output_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_motor_output_limit);
	}
}
void lv_menu_screen_spinbox_motor_int_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_motor_int_limit);
	}
}
void lv_menu_screen_spinbox_motor_int_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_motor_int_limit);
	}
}
void lv_menu_screen_spinbox_turn_kp_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_turn_kp);
	}
}
void lv_menu_screen_spinbox_turn_kp_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_turn_kp);
	}
}
void lv_menu_screen_spinbox_turn_ki_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_turn_ki);
	}
}
void lv_menu_screen_spinbox_turn_ki_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_turn_ki);
	}
}
void lv_menu_screen_spinbox_turn_kd_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_turn_kd);
	}
}
void lv_menu_screen_spinbox_turn_kd_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_turn_kd);
	}
}
void lv_menu_screen_spinbox_turn_output_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_turn_output_limit);
	}
}
void lv_menu_screen_spinbox_turn_output_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_turn_output_limit);
	}
}
void lv_menu_screen_spinbox_turn_int_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_turn_int_limit);
	}
}
void lv_menu_screen_spinbox_turn_int_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_turn_int_limit);
	}
}
void lv_menu_screen_spinbox_kp_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_kp);
	}
}
void lv_menu_screen_spinbox_kp_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_kp);
	}
}
void lv_menu_screen_spinbox_loc_x_ki_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_x_ki);
	}
}
void lv_menu_screen_spinbox_loc_x_ki_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_x_ki);
	}
}
void lv_menu_screen_spinbox_loc_x_kd_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_x_kd);
	}
}
void lv_menu_screen_spinbox_loc_x_kd_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_x_kd);
	}
}
void lv_menu_screen_spinbox_loc_x_output_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_x_output_limit);
	}
}
void lv_menu_screen_spinbox_loc_x_output_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_x_output_limit);
	}
}
void lv_menu_screen_spinbox_loc_x_int_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_x_int_limit);
	}
}
void lv_menu_screen_spinbox_loc_x_int_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_x_int_limit);
	}
}
void lv_menu_screen_spinbox_loc_y_kp_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_y_kp);
	}
}
void lv_menu_screen_spinbox_loc_y_kp_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_y_kp);
	}
}
void lv_menu_screen_spinbox_loc_y_ki_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_y_ki);
	}
}
void lv_menu_screen_spinbox_loc_y_ki_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_y_ki);
	}
}
void lv_menu_screen_spinbox_loc_y_kd_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_y_kd);
	}
}
void lv_menu_screen_spinbox_loc_y_kd_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_y_kd);
	}
}
void lv_menu_screen_spinbox_loc_y_output_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_y_output_limit);
	}
}
void lv_menu_screen_spinbox_loc_y_output_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_y_output_limit);
	}
}
void lv_menu_screen_spinbox_loc_y_int_limit_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loc_y_int_limit);
	}
}
void lv_menu_screen_spinbox_loc_y_int_limit_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loc_y_int_limit);
	}
}
void lv_menu_screen_spinbox_loaction_alpha_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loaction_alpha);
	}
}
void lv_menu_screen_spinbox_loaction_alpha_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loaction_alpha);
	}
}
void lv_menu_screen_spinbox_loaction_beta_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loaction_beta);
	}
}
void lv_menu_screen_spinbox_loaction_beta_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loaction_beta);
	}
}
void lv_menu_screen_spinbox_loaction_theta_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_loaction_theta);
	}
}
void lv_menu_screen_spinbox_loaction_theta_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_loaction_theta);
	}
}
void lv_menu_screen_spinbox_motor_deadlock_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_motor_deadlock);
	}
}
void lv_menu_screen_spinbox_motor_deadlock_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_motor_deadlock);
	}
}
void lv_menu_screen_spinbox_low_power_value_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_low_power_value);
	}
}
void lv_menu_screen_spinbox_low_power_value_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_low_power_value);
	}
}
void lv_menu_screen_spinbox_front_angle_threshold_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_front_angle_threshold);
	}
}
void lv_menu_screen_spinbox_front_angle_threshold_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_front_angle_threshold);
	}
}
void lv_menu_screen_spinbox_side_angle_threshold_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_side_angle_threshold);
	}
}
void lv_menu_screen_spinbox_side_angle_threshold_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_side_angle_threshold);
	}
}
void lv_menu_screen_spinbox_front_angle_range_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_front_angle_range);
	}
}
void lv_menu_screen_spinbox_front_angle_range_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_front_angle_range);
	}
}
void lv_menu_screen_spinbox_distance_threshold_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_distance_threshold);
	}
}
void lv_menu_screen_spinbox_distance_threshold_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_distance_threshold);
	}
}
void lv_menu_screen_spinbox_ultrasonic_threshold_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_ultrasonic_threshold);
	}
}
void lv_menu_screen_spinbox_ultrasonic_threshold_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_ultrasonic_threshold);
	}
}
void lv_menu_screen_spinbox_ctrl_speed_t_gain_increment_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_increment(guider_ui.menu_screen_spinbox_ctrl_speed_t_gain);
	}
}
void lv_menu_screen_spinbox_ctrl_speed_t_gain_decrement_event_cb(lv_event_t * event)
{
	lv_event_code_t code = lv_event_get_code(event);
	if(code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LONG_PRESSED_REPEAT){
	  lv_spinbox_decrement(guider_ui.menu_screen_spinbox_ctrl_speed_t_gain);
	}
}

