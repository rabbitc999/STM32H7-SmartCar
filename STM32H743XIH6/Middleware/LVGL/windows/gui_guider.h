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
	lv_obj_t *main_screen_canvas_servo_action;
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
	lv_obj_t *menu_screen_tabview_menu_tab_5;
	lv_obj_t *menu_screen_tabview_menu_tab_6;
	lv_obj_t *menu_screen_chart_plot_remote;
	lv_chart_series_t *menu_screen_chart_plot_remote_0;
	lv_obj_t *menu_screen_btn_move_save;
	lv_obj_t *menu_screen_btn_move_save_label;
	lv_obj_t *menu_screen_tabview_move;
	lv_obj_t *menu_screen_tabview_move_tab_1;
	lv_obj_t *menu_screen_tabview_move_tab_2;
	lv_obj_t *menu_screen_tabview_move_tab_3;
	lv_obj_t *menu_screen_tabview_move_tab_4;
	lv_obj_t *menu_screen_tabview_move_tab_5;
	lv_obj_t *menu_screen_tabview_move_tab_6;
	lv_obj_t *menu_screen_spinbox_motor_kp;
	lv_obj_t *menu_screen_spinbox_motor_kp_btn;
	lv_obj_t *menu_screen_spinbox_motor_kp_btn_minus;
	lv_obj_t *menu_screen_slider_motor_kp;
	lv_obj_t *menu_screen_label_motor_kp;
	lv_obj_t *menu_screen_spinbox_motor_ki;
	lv_obj_t *menu_screen_spinbox_motor_ki_btn;
	lv_obj_t *menu_screen_spinbox_motor_ki_btn_minus;
	lv_obj_t *menu_screen_slider_motor_ki;
	lv_obj_t *menu_screen_label_motor_ki;
	lv_obj_t *menu_screen_spinbox_motor_kd;
	lv_obj_t *menu_screen_spinbox_motor_kd_btn;
	lv_obj_t *menu_screen_spinbox_motor_kd_btn_minus;
	lv_obj_t *menu_screen_slider_motor_kd;
	lv_obj_t *menu_screen_label_motor_kd;
	lv_obj_t *menu_screen_label_motor_output_limit;
	lv_obj_t *menu_screen_spinbox_motor_output_limit;
	lv_obj_t *menu_screen_spinbox_motor_output_limit_btn;
	lv_obj_t *menu_screen_spinbox_motor_output_limit_btn_minus;
	lv_obj_t *menu_screen_label_motor_int_limit;
	lv_obj_t *menu_screen_spinbox_motor_int_limit;
	lv_obj_t *menu_screen_spinbox_motor_int_limit_btn;
	lv_obj_t *menu_screen_spinbox_motor_int_limit_btn_minus;
	lv_obj_t *menu_screen_spinbox_turn_kp;
	lv_obj_t *menu_screen_spinbox_turn_kp_btn;
	lv_obj_t *menu_screen_spinbox_turn_kp_btn_minus;
	lv_obj_t *menu_screen_slider_turn_kp;
	lv_obj_t *menu_screen_spinbox_turn_ki;
	lv_obj_t *menu_screen_spinbox_turn_ki_btn;
	lv_obj_t *menu_screen_spinbox_turn_ki_btn_minus;
	lv_obj_t *menu_screen_slider_turn_ki;
	lv_obj_t *menu_screen_spinbox_turn_kd;
	lv_obj_t *menu_screen_spinbox_turn_kd_btn;
	lv_obj_t *menu_screen_spinbox_turn_kd_btn_minus;
	lv_obj_t *menu_screen_slider_turn_kd;
	lv_obj_t *menu_screen_label_turn_kp;
	lv_obj_t *menu_screen_label_turn_ki;
	lv_obj_t *menu_screen_label_turn_kd;
	lv_obj_t *menu_screen_label_turn_int_limit;
	lv_obj_t *menu_screen_label_turn_output_limit;
	lv_obj_t *menu_screen_spinbox_turn_output_limit;
	lv_obj_t *menu_screen_spinbox_turn_output_limit_btn;
	lv_obj_t *menu_screen_spinbox_turn_output_limit_btn_minus;
	lv_obj_t *menu_screen_spinbox_turn_int_limit;
	lv_obj_t *menu_screen_spinbox_turn_int_limit_btn;
	lv_obj_t *menu_screen_spinbox_turn_int_limit_btn_minus;
	lv_obj_t *menu_screen_spinbox_kp;
	lv_obj_t *menu_screen_spinbox_kp_btn;
	lv_obj_t *menu_screen_spinbox_kp_btn_minus;
	lv_obj_t *menu_screen_slider_loc_x_kp;
	lv_obj_t *menu_screen_spinbox_loc_x_ki;
	lv_obj_t *menu_screen_spinbox_loc_x_ki_btn;
	lv_obj_t *menu_screen_spinbox_loc_x_ki_btn_minus;
	lv_obj_t *menu_screen_slider_loc_x_ki;
	lv_obj_t *menu_screen_spinbox_loc_x_kd;
	lv_obj_t *menu_screen_spinbox_loc_x_kd_btn;
	lv_obj_t *menu_screen_spinbox_loc_x_kd_btn_minus;
	lv_obj_t *menu_screen_slider_loc_x_kd;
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
	lv_obj_t *menu_screen_slider_loc_y_kp;
	lv_obj_t *menu_screen_spinbox_loc_y_ki;
	lv_obj_t *menu_screen_spinbox_loc_y_ki_btn;
	lv_obj_t *menu_screen_spinbox_loc_y_ki_btn_minus;
	lv_obj_t *menu_screen_slider_loc_y_ki;
	lv_obj_t *menu_screen_spinbox_loc_y_kd;
	lv_obj_t *menu_screen_spinbox_loc_y_kd_btn;
	lv_obj_t *menu_screen_spinbox_loc_y_kd_btn_minus;
	lv_obj_t *menu_screen_slider_loc_y_kd;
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
	lv_obj_t *menu_screen_spinbox_loaction_alpha;
	lv_obj_t *menu_screen_spinbox_loaction_alpha_btn;
	lv_obj_t *menu_screen_spinbox_loaction_alpha_btn_minus;
	lv_obj_t *menu_screen_slider_loaction_alpha;
	lv_obj_t *menu_screen_spinbox_loaction_beta;
	lv_obj_t *menu_screen_spinbox_loaction_beta_btn;
	lv_obj_t *menu_screen_spinbox_loaction_beta_btn_minus;
	lv_obj_t *menu_screen_slider_loaction_beta;
	lv_obj_t *menu_screen_spinbox_loaction_theta;
	lv_obj_t *menu_screen_spinbox_loaction_theta_btn;
	lv_obj_t *menu_screen_spinbox_loaction_theta_btn_minus;
	lv_obj_t *menu_screen_slider_loaction_theta;
	lv_obj_t *menu_screen_label_loaction_alpha_text;
	lv_obj_t *menu_screen_label_loaction_beta_text;
	lv_obj_t *menu_screen_label_loaction_theta_text;
	lv_obj_t *menu_screen_label_car_location_text;
	lv_obj_t *menu_screen_label_car_location;
	lv_obj_t *menu_screen_spinbox_motor_deadlock;
	lv_obj_t *menu_screen_spinbox_motor_deadlock_btn;
	lv_obj_t *menu_screen_spinbox_motor_deadlock_btn_minus;
	lv_obj_t *menu_screen_slider_motor_deadlock;
	lv_obj_t *menu_screen_label_motor_deadlock;
	lv_obj_t *menu_screen_chart_imu_data;
	lv_chart_series_t *menu_screen_chart_imu_data_0;
	lv_chart_series_t *menu_screen_chart_imu_data_1;
	lv_chart_series_t *menu_screen_chart_imu_data_2;
	lv_obj_t *menu_screen_btn_imu_zero;
	lv_obj_t *menu_screen_btn_imu_zero_label;
	lv_obj_t *menu_screen_label_gyro_x_text;
	lv_obj_t *menu_screen_btn_imu_fix;
	lv_obj_t *menu_screen_btn_imu_fix_label;
	lv_obj_t *menu_screen_label_accel_x;
	lv_obj_t *menu_screen_label_accel_y;
	lv_obj_t *menu_screen_label_accel_y_text;
	lv_obj_t *menu_screen_label_accel_z;
	lv_obj_t *menu_screen_label_accel_z_text;
	lv_obj_t *menu_screen_label_gyro_z;
	lv_obj_t *menu_screen_label_gyro_x;
	lv_obj_t *menu_screen_label_gyro_y;
	lv_obj_t *menu_screen_label_gyro_z_text;
	lv_obj_t *menu_screen_label_gyro_y_text;
	lv_obj_t *menu_screen_label_accel_x_text;
	lv_obj_t *menu_screen_label_mag_x;
	lv_obj_t *menu_screen_label_mag_y;
	lv_obj_t *menu_screen_label_mag_z;
	lv_obj_t *menu_screen_label_mag_z_text;
	lv_obj_t *menu_screen_label_mag_y_text;
	lv_obj_t *menu_screen_label_mag_x_text;
	lv_obj_t *menu_screen_label_yaw_text;
	lv_obj_t *menu_screen_label_pitch_text;
	lv_obj_t *menu_screen_label_roll_text;
	lv_obj_t *menu_screen_label_yaw;
	lv_obj_t *menu_screen_label_pitch;
	lv_obj_t *menu_screen_label_roll;
	lv_obj_t *menu_screen_label_pressure_text;
	lv_obj_t *menu_screen_label_height_text;
	lv_obj_t *menu_screen_label_temperuate_text;
	lv_obj_t *menu_screen_label_temperuate;
	lv_obj_t *menu_screen_label_height;
	lv_obj_t *menu_screen_label_pressure;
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
	lv_obj_t *menu_screen_canvas_lidar;
	lv_obj_t *menu_screen_label_front_angle_threshold;
	lv_obj_t *menu_screen_label_side_angle_threshold;
	lv_obj_t *menu_screen_label_front_angle_range;
	lv_obj_t *menu_screen_label_distance_threshold;
	lv_obj_t *menu_screen_label_ultrasonic_threshold;
	lv_obj_t *menu_screen_label_ctrl_speed_t_gain;
	lv_obj_t *menu_screen_spinbox_front_angle_threshold;
	lv_obj_t *menu_screen_spinbox_front_angle_threshold_btn;
	lv_obj_t *menu_screen_spinbox_front_angle_threshold_btn_minus;
	lv_obj_t *menu_screen_spinbox_side_angle_threshold;
	lv_obj_t *menu_screen_spinbox_side_angle_threshold_btn;
	lv_obj_t *menu_screen_spinbox_side_angle_threshold_btn_minus;
	lv_obj_t *menu_screen_spinbox_front_angle_range;
	lv_obj_t *menu_screen_spinbox_front_angle_range_btn;
	lv_obj_t *menu_screen_spinbox_front_angle_range_btn_minus;
	lv_obj_t *menu_screen_spinbox_distance_threshold;
	lv_obj_t *menu_screen_spinbox_distance_threshold_btn;
	lv_obj_t *menu_screen_spinbox_distance_threshold_btn_minus;
	lv_obj_t *menu_screen_spinbox_ultrasonic_threshold;
	lv_obj_t *menu_screen_spinbox_ultrasonic_threshold_btn;
	lv_obj_t *menu_screen_spinbox_ultrasonic_threshold_btn_minus;
	lv_obj_t *menu_screen_spinbox_ctrl_speed_t_gain;
	lv_obj_t *menu_screen_spinbox_ctrl_speed_t_gain_btn;
	lv_obj_t *menu_screen_spinbox_ctrl_speed_t_gain_btn_minus;
	lv_obj_t *menu_screen_btn_lidar_save;
	lv_obj_t *menu_screen_btn_lidar_save_label;
	lv_obj_t *menu_screen_btn_param_ret_main;
	lv_obj_t *menu_screen_btn_param_ret_main_label;
	lv_obj_t *menu_screen_btn_file_list;
	lv_obj_t *menu_screen_btn_file_list_label;
	lv_obj_t *menu_screen_btn_config_file;
	lv_obj_t *menu_screen_btn_config_file_label;
	lv_obj_t *file_list_screen;
	bool file_list_screen_del;
	lv_obj_t *file_list_screen_list_file_list;
	lv_obj_t *file_list_screen_list_file_list_item0;
	lv_obj_t *file_list_screen_list_file_list_item1;
	lv_obj_t *file_list_screen_ta_file_content;
	lv_obj_t *file_list_screen_label_file_list_text;
	lv_obj_t *file_list_screen_label_file_content_text;
	lv_obj_t *file_list_screen_label_file_operator_text;
	lv_obj_t *file_list_screen_btn_create_file;
	lv_obj_t *file_list_screen_btn_create_file_label;
	lv_obj_t *file_list_screen_btn_delete_file;
	lv_obj_t *file_list_screen_btn_delete_file_label;
	lv_obj_t *file_list_screen_btn_edit_file;
	lv_obj_t *file_list_screen_btn_edit_file_label;
	lv_obj_t *file_list_screen_btn_ret_prev_level;
	lv_obj_t *file_list_screen_btn_ret_prev_level_label;
	lv_obj_t *file_list_screen_label_path_text;
	lv_obj_t *file_list_screen_label_path;
	lv_obj_t *file_list_screen_img_file_content;
	lv_obj_t *config_file_screen;
	bool config_file_screen_del;
	lv_obj_t *config_file_screen_list_config_file_list;
	lv_obj_t *config_file_screen_list_config_file_list_item0;
	lv_obj_t *config_file_screen_label_file_content_text;
	lv_obj_t *config_file_screen_label_file_content;
	lv_obj_t *config_file_screen_label_file_operator;
	lv_obj_t *config_file_screen_btn_add_config;
	lv_obj_t *config_file_screen_btn_add_config_label;
	lv_obj_t *config_file_screen_btn_delete_config;
	lv_obj_t *config_file_screen_btn_delete_config_label;
	lv_obj_t *config_file_screen_btn_replace_config;
	lv_obj_t *config_file_screen_btn_replace_config_label;
	lv_obj_t *config_file_screen_btn_load_config;
	lv_obj_t *config_file_screen_btn_load_config_label;
	lv_obj_t *config_file_screen_btn_prev_screen;
	lv_obj_t *config_file_screen_btn_prev_screen_label;
	lv_obj_t *config_file_screen_cont_table_file_content;
	lv_obj_t *config_file_screen_table_file_content;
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
void setup_scr_file_list_screen(lv_ui *ui);
void setup_scr_config_file_screen(lv_ui *ui);

LV_FONT_DECLARE(CH_Font_12)
LV_FONT_DECLARE(CH_Font_16)
LV_FONT_DECLARE(CH_Font_24)
LV_FONT_DECLARE(CH_Font_32)


#ifdef __cplusplus
}
#endif
#endif
