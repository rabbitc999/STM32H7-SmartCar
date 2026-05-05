/*
* Copyright 2026 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"


typedef struct
{
  
	lv_obj_t *main_screen;
	bool main_screen_del;
	lv_obj_t *main_screen_tabview;
	lv_obj_t *main_screen_tabview_tab_1;
	lv_obj_t *main_screen_tabview_tab_2;
	lv_obj_t *main_screen_label_title;
	lv_obj_t *main_screen_btn_menu;
	lv_obj_t *main_screen_btn_menu_label;
	lv_obj_t *main_screen_label_lidar_text;
	lv_obj_t *main_screen_label_battery_vol_text;
	lv_obj_t *main_screen_label_car_mode_text;
	lv_obj_t *main_screen_label_main_yaw_text;
	lv_obj_t *main_screen_label_main_yaw;
	lv_obj_t *main_screen_label_lidar;
	lv_obj_t *main_screen_label_battery_vol;
	lv_obj_t *main_screen_label_car_mode;
	lv_obj_t *main_screen_label_rtc_text;
	lv_obj_t *main_screen_label_rtc;
	lv_obj_t *main_screen_label_cs200a_front_text;
	lv_obj_t *main_screen_label_cs200a_front;
	lv_obj_t *main_screen_label_cs200a_back_text;
	lv_obj_t *main_screen_label_cs200a_back;
	lv_obj_t *main_screen_label_remote_text;
	lv_obj_t *main_screen_label_remote;
	lv_obj_t *main_screen_label_light_pwm_text;
	lv_obj_t *main_screen_label_light_pwm;
	lv_obj_t *main_screen_canvas_main_lidar;
	lv_obj_t *main_screen_label_servo_text;
	lv_obj_t *main_screen_btn_usb_mode;
	lv_obj_t *main_screen_btn_usb_mode_label;
	lv_obj_t *main_screen_btn_stop_mode;
	lv_obj_t *main_screen_btn_stop_mode_label;
	lv_obj_t *main_screen_btn_remote_mode;
	lv_obj_t *main_screen_btn_remote_mode_label;
	lv_obj_t *main_screen_btn_avoidance_mode;
	lv_obj_t *main_screen_btn_avoidance_mode_label;
	lv_obj_t *main_screen_label_servo1_angle_text;
	lv_obj_t *main_screen_label_servo2_angle_text;
	lv_obj_t *main_screen_label_servo1_angle;
	lv_obj_t *main_screen_label_servo2_angle;
	lv_obj_t *main_screen_label_info_text;
	lv_obj_t *main_screen_label_info_1;
	lv_obj_t *main_screen_label_info_2;
	lv_obj_t *main_screen_canvas_main_map;
	lv_obj_t *main_screen_btn_create_map;
	lv_obj_t *main_screen_btn_create_map_label;
	lv_obj_t *main_screen_btn_set_pos_point;
	lv_obj_t *main_screen_btn_set_pos_point_label;
	lv_obj_t *main_screen_label_pos_text;
	lv_obj_t *main_screen_label_pos;
	lv_obj_t *menu_screen;
	bool menu_screen_del;
	lv_obj_t *menu_screen_tabview_menu;
	lv_obj_t *menu_screen_tabview_menu_tab_1;
	lv_obj_t *menu_screen_tabview_menu_tab_2;
	lv_obj_t *menu_screen_tabview_menu_tab_3;
	lv_obj_t *menu_screen_tabview_menu_tab_4;
	lv_obj_t *menu_screen_btn_move_save;
	lv_obj_t *menu_screen_btn_move_save_label;
	lv_obj_t *menu_screen_tabview_move;
	lv_obj_t *menu_screen_tabview_move_tab_1;
	lv_obj_t *menu_screen_tabview_move_tab_2;
	lv_obj_t *menu_screen_tabview_move_tab_3;
	lv_obj_t *menu_screen_spinbox_loc_x_kp;
	lv_obj_t *menu_screen_spinbox_loc_x_kp_btn;
	lv_obj_t *menu_screen_spinbox_loc_x_kp_btn_minus;
	lv_obj_t *menu_screen_spinbox_loc_x_ki;
	lv_obj_t *menu_screen_spinbox_loc_x_ki_btn;
	lv_obj_t *menu_screen_spinbox_loc_x_ki_btn_minus;
	lv_obj_t *menu_screen_spinbox_loc_x_kd;
	lv_obj_t *menu_screen_spinbox_loc_x_kd_btn;
	lv_obj_t *menu_screen_spinbox_loc_x_kd_btn_minus;
	lv_obj_t *menu_screen_label_loc_x_kp;
	lv_obj_t *menu_screen_label_loc_x_ki;
	lv_obj_t *menu_screen_label_loc_x_kd;
	lv_obj_t *menu_screen_label_loc_x_int_limit;
	lv_obj_t *menu_screen_label_loc_x_output_lilit;
	lv_obj_t *menu_screen_spinbox_loc_x_output_limit;
	lv_obj_t *menu_screen_spinbox_loc_x_output_limit_btn;
	lv_obj_t *menu_screen_spinbox_loc_x_output_limit_btn_minus;
	lv_obj_t *menu_screen_spinbox_loc_x_int_limit;
	lv_obj_t *menu_screen_spinbox_loc_x_int_limit_btn;
	lv_obj_t *menu_screen_spinbox_loc_x_int_limit_btn_minus;
	lv_obj_t *menu_screen_spinbox_loc_y_kp;
	lv_obj_t *menu_screen_spinbox_loc_y_kp_btn;
	lv_obj_t *menu_screen_spinbox_loc_y_kp_btn_minus;
	lv_obj_t *menu_screen_spinbox_loc_y_ki;
	lv_obj_t *menu_screen_spinbox_loc_y_ki_btn;
	lv_obj_t *menu_screen_spinbox_loc_y_ki_btn_minus;
	lv_obj_t *menu_screen_spinbox_loc_y_kd;
	lv_obj_t *menu_screen_spinbox_loc_y_kd_btn;
	lv_obj_t *menu_screen_spinbox_loc_y_kd_btn_minus;
	lv_obj_t *menu_screen_label_loc_y_kp;
	lv_obj_t *menu_screen_label_loc_y_ki;
	lv_obj_t *menu_screen_label_loc_y_kd;
	lv_obj_t *menu_screen_label_loc_y_int_limit;
	lv_obj_t *menu_screen_label_loc_y_output_limit;
	lv_obj_t *menu_screen_spinbox_loc_y_output_limit;
	lv_obj_t *menu_screen_spinbox_loc_y_output_limit_btn;
	lv_obj_t *menu_screen_spinbox_loc_y_output_limit_btn_minus;
	lv_obj_t *menu_screen_spinbox_loc_y_int_limit;
	lv_obj_t *menu_screen_spinbox_loc_y_int_limit_btn;
	lv_obj_t *menu_screen_spinbox_loc_y_int_limit_btn_minus;
	lv_obj_t *menu_screen_spinbox_location_K1;
	lv_obj_t *menu_screen_spinbox_location_K1_btn;
	lv_obj_t *menu_screen_spinbox_location_K1_btn_minus;
	lv_obj_t *menu_screen_spinbox_location_K2;
	lv_obj_t *menu_screen_spinbox_location_K2_btn;
	lv_obj_t *menu_screen_spinbox_location_K2_btn_minus;
	lv_obj_t *menu_screen_spinbox_location_theta;
	lv_obj_t *menu_screen_spinbox_location_theta_btn;
	lv_obj_t *menu_screen_spinbox_location_theta_btn_minus;
	lv_obj_t *menu_screen_label_location_alpha_text;
	lv_obj_t *menu_screen_label_location_beta_text;
	lv_obj_t *menu_screen_label_location_theta_text;
	lv_obj_t *menu_screen_label_car_location_text;
	lv_obj_t *menu_screen_label_car_location;
	lv_obj_t *menu_screen_ddlist_com2_band;
	lv_obj_t *menu_screen_ddlist_com2_parity;
	lv_obj_t *menu_screen_ddlist_com2_stopbits;
	lv_obj_t *menu_screen_label_com2_text;
	lv_obj_t *menu_screen_label_band_text;
	lv_obj_t *menu_screen_label_parity_text;
	lv_obj_t *menu_screen_label_stopbits_text;
	lv_obj_t *menu_screen_label_cmd_receive_text;
	lv_obj_t *menu_screen_label_com_checker_text;
	lv_obj_t *menu_screen_sw_com2_cmd_receive;
	lv_obj_t *menu_screen_sw_com2_checker;
	lv_obj_t *menu_screen_label_com4_text;
	lv_obj_t *menu_screen_ddlist_com4_band;
	lv_obj_t *menu_screen_ddlist_com4_parity;
	lv_obj_t *menu_screen_ddlist_com4_stopbits;
	lv_obj_t *menu_screen_sw_com4_cmd_receive;
	lv_obj_t *menu_screen_sw_com4_checker;
	lv_obj_t *menu_screen_sw_com6_checker;
	lv_obj_t *menu_screen_sw_com6_cmd_receive;
	lv_obj_t *menu_screen_ddlist_com6_stopbits;
	lv_obj_t *menu_screen_ddlist_com6_parity;
	lv_obj_t *menu_screen_ddlist_com6_band;
	lv_obj_t *menu_screen_label_com6_text;
	lv_obj_t *menu_screen_label_com7_text;
	lv_obj_t *menu_screen_ddlist_com7_band;
	lv_obj_t *menu_screen_ddlist_com7_parity;
	lv_obj_t *menu_screen_ddlist_com7_stopbits;
	lv_obj_t *menu_screen_sw_com7_cmd_receive;
	lv_obj_t *menu_screen_sw_com7_checker;
	lv_obj_t *menu_screen_label_com_text;
	lv_obj_t *menu_screen_line_vline1;
	lv_obj_t *menu_screen_line_vline2;
	lv_obj_t *menu_screen_line_hline;
	lv_obj_t *menu_screen_btn_uart_application;
	lv_obj_t *menu_screen_btn_uart_application_label;
	lv_obj_t *menu_screen_btn_uart_save;
	lv_obj_t *menu_screen_btn_uart_save_label;
	lv_obj_t *menu_screen_label_beep_open_text;
	lv_obj_t *menu_screen_sw_beep_open;
	lv_obj_t *menu_screen_sw_low_power;
	lv_obj_t *menu_screen_label_low_power_text;
	lv_obj_t *menu_screen_label_nrf24l01_text;
	lv_obj_t *menu_screen_sw_nrf24l01;
	lv_obj_t *menu_screen_label_esp8266_text;
	lv_obj_t *menu_screen_sw_esp8266;
	lv_obj_t *menu_screen_label_bluetooth_text;
	lv_obj_t *menu_screen_sw_bluetooth;
	lv_obj_t *menu_screen_label_low_power_value_text;
	lv_obj_t *menu_screen_spinbox_low_power_value;
	lv_obj_t *menu_screen_spinbox_low_power_value_btn;
	lv_obj_t *menu_screen_spinbox_low_power_value_btn_minus;
	lv_obj_t *menu_screen_btn_other_save;
	lv_obj_t *menu_screen_btn_other_save_label;
	lv_obj_t *menu_screen_slider_low_power_value;
	lv_obj_t *menu_screen_label_pcb_version;
	lv_obj_t *menu_screen_label_pcb_version_text;
	lv_obj_t *menu_screen_label_project_orgization;
	lv_obj_t *menu_screen_label_project_orgization_text;
	lv_obj_t *menu_screen_label_project_version;
	lv_obj_t *menu_screen_label_project_version_text;
	lv_obj_t *menu_screen_label_project_name;
	lv_obj_t *menu_screen_label_project_name_text;
	lv_obj_t *menu_screen_label_project_another;
	lv_obj_t *menu_screen_label_project_another_text;
	lv_obj_t *menu_screen_btn_param_ret_main;
	lv_obj_t *menu_screen_btn_param_ret_main_label;
	lv_obj_t *menu_screen_btn_ret_old_ui;
	lv_obj_t *menu_screen_btn_ret_old_ui_label;
	lv_obj_t *menu_screen_btn_system_reset;
	lv_obj_t *menu_screen_btn_system_reset_label;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_scr_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, int32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                       uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                       lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_ui(lv_ui *ui);


extern lv_ui guider_ui;


void setup_scr_main_screen(lv_ui *ui);
void setup_scr_menu_screen(lv_ui *ui);

LV_FONT_DECLARE(CH_Font_12)
LV_FONT_DECLARE(CH_Font_16)
LV_FONT_DECLARE(CH_Font_24)
LV_FONT_DECLARE(CH_Font_32)


#ifdef __cplusplus
}
#endif
#endif
