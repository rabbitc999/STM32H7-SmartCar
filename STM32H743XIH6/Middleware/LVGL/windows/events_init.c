/*
* Copyright 2026 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif

static void main_screen_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_SCREEN_LOADED:
	{
		
		break;
	}
	case LV_EVENT_SCREEN_UNLOADED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void main_screen_btn_menu_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		ui_load_scr_animation(&guider_ui, &guider_ui.menu_screen, guider_ui.menu_screen_del, &guider_ui.main_screen_del, setup_scr_menu_screen, LV_SCR_LOAD_ANIM_OVER_BOTTOM, 200, 200, true, true);
		break;
	}
    default:
        break;
    }
}

void events_init_main_screen (lv_ui *ui)
{
	lv_obj_add_event_cb(ui->main_screen, main_screen_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->main_screen_btn_menu, main_screen_btn_menu_event_handler, LV_EVENT_ALL, ui);
}

static void menu_screen_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_SCREEN_LOADED:
	{
		
		break;
	}
	case LV_EVENT_SCREEN_UNLOADED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_motor_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_motor_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_motor_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_motor_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_motor_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_motor_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_motor_output_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_motor_int_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_turn_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_turn_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_turn_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_turn_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_turn_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_turn_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_turn_output_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_turn_int_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loc_x_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loc_x_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loc_x_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_output_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_int_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loc_y_kp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loc_y_ki_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loc_y_kd_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_output_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_int_limit_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loaction_alpha_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loaction_alpha_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loaction_beta_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loaction_beta_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_loaction_theta_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_loaction_theta_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_motor_deadlock_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_motor_deadlock_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_btn_uart_application_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_btn_uart_save_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_low_power_value_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_slider_low_power_value_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_front_angle_threshold_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_side_angle_threshold_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_front_angle_range_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_distance_threshold_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_ultrasonic_threshold_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_spinbox_ctrl_speed_t_gain_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_VALUE_CHANGED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void menu_screen_btn_param_ret_main_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		ui_load_scr_animation(&guider_ui, &guider_ui.main_screen, guider_ui.main_screen_del, &guider_ui.menu_screen_del, setup_scr_main_screen, LV_SCR_LOAD_ANIM_OVER_BOTTOM, 200, 200, true, true);
		break;
	}
    default:
        break;
    }
}

static void menu_screen_btn_file_list_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		ui_load_scr_animation(&guider_ui, &guider_ui.file_list_screen, guider_ui.file_list_screen_del, &guider_ui.menu_screen_del, setup_scr_file_list_screen, LV_SCR_LOAD_ANIM_OVER_BOTTOM, 200, 200, true, true);
		break;
	}
    default:
        break;
    }
}

static void menu_screen_btn_config_file_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		ui_load_scr_animation(&guider_ui, &guider_ui.config_file_screen, guider_ui.config_file_screen_del, &guider_ui.menu_screen_del, setup_scr_config_file_screen, LV_SCR_LOAD_ANIM_OVER_BOTTOM, 200, 200, true, true);
		break;
	}
    default:
        break;
    }
}

void events_init_menu_screen (lv_ui *ui)
{
	lv_obj_add_event_cb(ui->menu_screen, menu_screen_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_motor_kp, menu_screen_spinbox_motor_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_motor_kp, menu_screen_slider_motor_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_motor_ki, menu_screen_spinbox_motor_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_motor_ki, menu_screen_slider_motor_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_motor_kd, menu_screen_spinbox_motor_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_motor_kd, menu_screen_slider_motor_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_motor_output_limit, menu_screen_spinbox_motor_output_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_motor_int_limit, menu_screen_spinbox_motor_int_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_turn_kp, menu_screen_spinbox_turn_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_turn_kp, menu_screen_slider_turn_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_turn_ki, menu_screen_spinbox_turn_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_turn_ki, menu_screen_slider_turn_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_turn_kd, menu_screen_spinbox_turn_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_turn_kd, menu_screen_slider_turn_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_turn_output_limit, menu_screen_spinbox_turn_output_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_turn_int_limit, menu_screen_spinbox_turn_int_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_kp, menu_screen_spinbox_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loc_x_kp, menu_screen_slider_loc_x_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_ki, menu_screen_spinbox_loc_x_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loc_x_ki, menu_screen_slider_loc_x_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_kd, menu_screen_spinbox_loc_x_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loc_x_kd, menu_screen_slider_loc_x_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_output_limit, menu_screen_spinbox_loc_x_output_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_int_limit, menu_screen_spinbox_loc_x_int_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kp, menu_screen_spinbox_loc_y_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loc_y_kp, menu_screen_slider_loc_y_kp_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_ki, menu_screen_spinbox_loc_y_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loc_y_ki, menu_screen_slider_loc_y_ki_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kd, menu_screen_spinbox_loc_y_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loc_y_kd, menu_screen_slider_loc_y_kd_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_output_limit, menu_screen_spinbox_loc_y_output_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_int_limit, menu_screen_spinbox_loc_y_int_limit_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loaction_alpha, menu_screen_spinbox_loaction_alpha_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loaction_alpha, menu_screen_slider_loaction_alpha_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loaction_beta, menu_screen_spinbox_loaction_beta_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loaction_beta, menu_screen_slider_loaction_beta_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loaction_theta, menu_screen_spinbox_loaction_theta_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_loaction_theta, menu_screen_slider_loaction_theta_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_motor_deadlock, menu_screen_spinbox_motor_deadlock_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_motor_deadlock, menu_screen_slider_motor_deadlock_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_btn_uart_application, menu_screen_btn_uart_application_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_btn_uart_save, menu_screen_btn_uart_save_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_low_power_value, menu_screen_spinbox_low_power_value_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_slider_low_power_value, menu_screen_slider_low_power_value_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_front_angle_threshold, menu_screen_spinbox_front_angle_threshold_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_side_angle_threshold, menu_screen_spinbox_side_angle_threshold_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_front_angle_range, menu_screen_spinbox_front_angle_range_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_distance_threshold, menu_screen_spinbox_distance_threshold_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_ultrasonic_threshold, menu_screen_spinbox_ultrasonic_threshold_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_ctrl_speed_t_gain, menu_screen_spinbox_ctrl_speed_t_gain_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_btn_param_ret_main, menu_screen_btn_param_ret_main_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_btn_file_list, menu_screen_btn_file_list_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_btn_config_file, menu_screen_btn_config_file_event_handler, LV_EVENT_ALL, ui);
}

static void file_list_screen_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_SCREEN_LOADED:
	{
		lv_obj_add_flag(guider_ui.file_list_screen_img_file_content, LV_OBJ_FLAG_HIDDEN);
		
		break;
	}
    default:
        break;
    }
}

static void file_list_screen_btn_ret_prev_level_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		ui_load_scr_animation(&guider_ui, &guider_ui.menu_screen, guider_ui.menu_screen_del, &guider_ui.file_list_screen_del, setup_scr_menu_screen, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 200, true, true);
		break;
	}
    default:
        break;
    }
}

void events_init_file_list_screen (lv_ui *ui)
{
	lv_obj_add_event_cb(ui->file_list_screen, file_list_screen_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->file_list_screen_btn_ret_prev_level, file_list_screen_btn_ret_prev_level_event_handler, LV_EVENT_ALL, ui);
}

static void config_file_screen_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_SCREEN_LOADED:
	{
		
		break;
	}
	case LV_EVENT_SCREEN_UNLOADED:
	{
		
		break;
	}
    default:
        break;
    }
}

static void config_file_screen_btn_prev_screen_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		ui_load_scr_animation(&guider_ui, &guider_ui.menu_screen, guider_ui.menu_screen_del, &guider_ui.config_file_screen_del, setup_scr_menu_screen, LV_SCR_LOAD_ANIM_OVER_BOTTOM, 200, 200, true, true);
		break;
	}
    default:
        break;
    }
}

void events_init_config_file_screen (lv_ui *ui)
{
	lv_obj_add_event_cb(ui->config_file_screen, config_file_screen_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->config_file_screen_btn_prev_screen, config_file_screen_btn_prev_screen_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}
