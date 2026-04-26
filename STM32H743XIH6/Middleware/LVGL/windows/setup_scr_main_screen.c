/*
* Copyright 2026 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"

void setup_scr_main_screen(lv_ui *ui)
{
	//Write codes main_screen
	ui->main_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->main_screen, 800, 480);
	lv_obj_set_scrollbar_mode(ui->main_screen, LV_SCROLLBAR_MODE_AUTO);

	//Write style for main_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_tabview
	ui->main_screen_tabview = lv_tabview_create(ui->main_screen, LV_DIR_TOP, 45);
	lv_obj_set_pos(ui->main_screen_tabview, 0, 0);
	lv_obj_set_size(ui->main_screen_tabview, 800, 480);
	lv_obj_set_scrollbar_mode(ui->main_screen_tabview, LV_SCROLLBAR_MODE_OFF);

	//Write style for main_screen_tabview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_tabview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_tabview, lv_color_hex(0xeaeff3), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_tabview, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_tabview, lv_color_hex(0x4d4d4d), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_tabview, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_tabview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_tabview, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_tabview, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_tabview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_tabview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_tabview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_main_screen_tabview_extra_btnm_main_default
	static lv_style_t style_main_screen_tabview_extra_btnm_main_default;
	ui_init_style(&style_main_screen_tabview_extra_btnm_main_default);
	
	lv_style_set_bg_opa(&style_main_screen_tabview_extra_btnm_main_default, 255);
	lv_style_set_bg_color(&style_main_screen_tabview_extra_btnm_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_main_screen_tabview_extra_btnm_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_main_screen_tabview_extra_btnm_main_default, 0);
	lv_style_set_radius(&style_main_screen_tabview_extra_btnm_main_default, 0);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->main_screen_tabview), &style_main_screen_tabview_extra_btnm_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_main_screen_tabview_extra_btnm_items_default
	static lv_style_t style_main_screen_tabview_extra_btnm_items_default;
	ui_init_style(&style_main_screen_tabview_extra_btnm_items_default);
	
	lv_style_set_text_color(&style_main_screen_tabview_extra_btnm_items_default, lv_color_hex(0x4d4d4d));
	lv_style_set_text_font(&style_main_screen_tabview_extra_btnm_items_default, &CH_Font_12);
	lv_style_set_text_opa(&style_main_screen_tabview_extra_btnm_items_default, 255);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->main_screen_tabview), &style_main_screen_tabview_extra_btnm_items_default, LV_PART_ITEMS|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_main_screen_tabview_extra_btnm_items_checked
	static lv_style_t style_main_screen_tabview_extra_btnm_items_checked;
	ui_init_style(&style_main_screen_tabview_extra_btnm_items_checked);
	
	lv_style_set_text_color(&style_main_screen_tabview_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_text_font(&style_main_screen_tabview_extra_btnm_items_checked, &CH_Font_12);
	lv_style_set_text_opa(&style_main_screen_tabview_extra_btnm_items_checked, 255);
	lv_style_set_border_width(&style_main_screen_tabview_extra_btnm_items_checked, 4);
	lv_style_set_border_opa(&style_main_screen_tabview_extra_btnm_items_checked, 255);
	lv_style_set_border_color(&style_main_screen_tabview_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_border_side(&style_main_screen_tabview_extra_btnm_items_checked, LV_BORDER_SIDE_BOTTOM);
	lv_style_set_radius(&style_main_screen_tabview_extra_btnm_items_checked, 0);
	lv_style_set_bg_opa(&style_main_screen_tabview_extra_btnm_items_checked, 60);
	lv_style_set_bg_color(&style_main_screen_tabview_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_main_screen_tabview_extra_btnm_items_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->main_screen_tabview), &style_main_screen_tabview_extra_btnm_items_checked, LV_PART_ITEMS|LV_STATE_CHECKED);

	//Write codes 基础信息
	ui->main_screen_tabview_tab_1 = lv_tabview_add_tab(ui->main_screen_tabview,"基础信息");
	lv_obj_t * main_screen_tabview_tab_1_label = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(main_screen_tabview_tab_1_label, "");

	//Write codes main_screen_label_title
	ui->main_screen_label_title = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_title, "智能小车");
	lv_label_set_long_mode(ui->main_screen_label_title, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_title, 0, 0);
	lv_obj_set_size(ui->main_screen_label_title, 430, 32);

	//Write style for main_screen_label_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_title, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_title, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_title, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_title, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_title, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_title, 85, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_label_title, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_label_title, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_title, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_title, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_btn_menu
	ui->main_screen_btn_menu = lv_btn_create(ui->main_screen_tabview_tab_1);
	ui->main_screen_btn_menu_label = lv_label_create(ui->main_screen_btn_menu);
	lv_label_set_text(ui->main_screen_btn_menu_label, "进入菜单");
	lv_label_set_long_mode(ui->main_screen_btn_menu_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->main_screen_btn_menu_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->main_screen_btn_menu, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->main_screen_btn_menu_label, LV_PCT(100));
	lv_obj_set_pos(ui->main_screen_btn_menu, 670, 0);
	lv_obj_set_size(ui->main_screen_btn_menu, 80, 32);

	//Write style for main_screen_btn_menu, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_btn_menu, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_btn_menu, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_btn_menu, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_btn_menu, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_btn_menu, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_btn_menu, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_btn_menu, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_btn_menu, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_btn_menu, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_btn_menu, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_lidar_text
	ui->main_screen_label_lidar_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_lidar_text, "激光雷达：");
	lv_label_set_long_mode(ui->main_screen_label_lidar_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_lidar_text, 0, 32);
	lv_obj_set_size(ui->main_screen_label_lidar_text, 200, 32);

	//Write style for main_screen_label_lidar_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_lidar_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_lidar_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_lidar_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_lidar_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_lidar_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_lidar_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_lidar_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_lidar_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_lidar_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_lidar_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_lidar_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_lidar_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_lidar_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_lidar_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_battery_vol_text
	ui->main_screen_label_battery_vol_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_battery_vol_text, "电池电压：");
	lv_label_set_long_mode(ui->main_screen_label_battery_vol_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_battery_vol_text, 250, 32);
	lv_obj_set_size(ui->main_screen_label_battery_vol_text, 200, 32);

	//Write style for main_screen_label_battery_vol_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_battery_vol_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_battery_vol_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_battery_vol_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_battery_vol_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_battery_vol_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_battery_vol_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_battery_vol_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_battery_vol_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_battery_vol_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_battery_vol_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_battery_vol_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_battery_vol_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_battery_vol_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_battery_vol_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_car_mode_text
	ui->main_screen_label_car_mode_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_car_mode_text, "小车模式：");
	lv_label_set_long_mode(ui->main_screen_label_car_mode_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_car_mode_text, 0, 64);
	lv_obj_set_size(ui->main_screen_label_car_mode_text, 200, 32);

	//Write style for main_screen_label_car_mode_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_car_mode_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_car_mode_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_car_mode_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_car_mode_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_car_mode_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_car_mode_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_car_mode_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_car_mode_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_car_mode_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_car_mode_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_car_mode_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_car_mode_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_car_mode_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_car_mode_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_main_yaw_text
	ui->main_screen_label_main_yaw_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_main_yaw_text, "运动方向：");
	lv_label_set_long_mode(ui->main_screen_label_main_yaw_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_main_yaw_text, 250, 64);
	lv_obj_set_size(ui->main_screen_label_main_yaw_text, 200, 32);

	//Write style for main_screen_label_main_yaw_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_main_yaw_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_main_yaw_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_main_yaw_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_main_yaw_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_main_yaw_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_main_yaw_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_main_yaw_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_main_yaw_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_main_yaw_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_main_yaw_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_main_yaw_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_main_yaw_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_main_yaw_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_main_yaw_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_main_yaw
	ui->main_screen_label_main_yaw = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_main_yaw, "0.01度");
	lv_label_set_long_mode(ui->main_screen_label_main_yaw, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_main_yaw, 351, 64);
	lv_obj_set_size(ui->main_screen_label_main_yaw, 100, 32);

	//Write style for main_screen_label_main_yaw, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_main_yaw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_main_yaw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_main_yaw, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_main_yaw, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_main_yaw, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_main_yaw, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_main_yaw, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_main_yaw, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_main_yaw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_main_yaw, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_main_yaw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_main_yaw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_main_yaw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_main_yaw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_lidar
	ui->main_screen_label_lidar = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_lidar, "N10");
	lv_label_set_long_mode(ui->main_screen_label_lidar, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_lidar, 100, 32);
	lv_obj_set_size(ui->main_screen_label_lidar, 100, 32);

	//Write style for main_screen_label_lidar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_lidar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_lidar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_lidar, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_lidar, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_lidar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_lidar, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_lidar, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_lidar, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_lidar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_lidar, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_lidar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_lidar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_lidar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_lidar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_battery_vol
	ui->main_screen_label_battery_vol = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_battery_vol, "11.1V");
	lv_label_set_long_mode(ui->main_screen_label_battery_vol, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_battery_vol, 350, 32);
	lv_obj_set_size(ui->main_screen_label_battery_vol, 100, 32);

	//Write style for main_screen_label_battery_vol, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_battery_vol, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_battery_vol, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_battery_vol, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_battery_vol, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_battery_vol, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_battery_vol, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_battery_vol, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_battery_vol, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_battery_vol, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_battery_vol, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_battery_vol, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_battery_vol, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_battery_vol, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_battery_vol, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_car_mode
	ui->main_screen_label_car_mode = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_car_mode, "停止模式");
	lv_label_set_long_mode(ui->main_screen_label_car_mode, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_car_mode, 100, 64);
	lv_obj_set_size(ui->main_screen_label_car_mode, 100, 32);

	//Write style for main_screen_label_car_mode, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_car_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_car_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_car_mode, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_car_mode, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_car_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_car_mode, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_car_mode, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_car_mode, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_car_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_car_mode, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_car_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_car_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_car_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_car_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_rtc_text
	ui->main_screen_label_rtc_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_rtc_text, "RTC时钟：");
	lv_label_set_long_mode(ui->main_screen_label_rtc_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_rtc_text, 0, 96);
	lv_obj_set_size(ui->main_screen_label_rtc_text, 200, 32);

	//Write style for main_screen_label_rtc_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_rtc_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_rtc_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_rtc_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_rtc_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_rtc_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_rtc_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_rtc_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_rtc_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_rtc_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_rtc_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_rtc_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_rtc_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_rtc_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_rtc_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_rtc
	ui->main_screen_label_rtc = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_rtc, "2026-04-15 19:48:00");
	lv_label_set_long_mode(ui->main_screen_label_rtc, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_rtc, 100, 96);
	lv_obj_set_size(ui->main_screen_label_rtc, 300, 32);

	//Write style for main_screen_label_rtc, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_rtc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_rtc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_rtc, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_rtc, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_rtc, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_rtc, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_rtc, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_rtc, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_rtc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_rtc, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_rtc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_rtc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_rtc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_rtc, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_cs200a_front_text
	ui->main_screen_label_cs200a_front_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_cs200a_front_text, "前超声波：");
	lv_label_set_long_mode(ui->main_screen_label_cs200a_front_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_cs200a_front_text, 0, 128);
	lv_obj_set_size(ui->main_screen_label_cs200a_front_text, 200, 32);

	//Write style for main_screen_label_cs200a_front_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_cs200a_front_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_cs200a_front_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_cs200a_front_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_cs200a_front_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_cs200a_front_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_cs200a_front_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_cs200a_front_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_cs200a_front_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_cs200a_front_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_cs200a_front_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_cs200a_front_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_cs200a_front_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_cs200a_front_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_cs200a_front_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_cs200a_front
	ui->main_screen_label_cs200a_front = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_cs200a_front, "7.5cm");
	lv_label_set_long_mode(ui->main_screen_label_cs200a_front, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_cs200a_front, 100, 128);
	lv_obj_set_size(ui->main_screen_label_cs200a_front, 100, 32);

	//Write style for main_screen_label_cs200a_front, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_cs200a_front, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_cs200a_front, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_cs200a_front, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_cs200a_front, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_cs200a_front, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_cs200a_front, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_cs200a_front, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_cs200a_front, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_cs200a_front, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_cs200a_front, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_cs200a_front, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_cs200a_front, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_cs200a_front, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_cs200a_front, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_cs200a_back_text
	ui->main_screen_label_cs200a_back_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_cs200a_back_text, "后超声波：");
	lv_label_set_long_mode(ui->main_screen_label_cs200a_back_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_cs200a_back_text, 250, 128);
	lv_obj_set_size(ui->main_screen_label_cs200a_back_text, 200, 32);

	//Write style for main_screen_label_cs200a_back_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_cs200a_back_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_cs200a_back_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_cs200a_back_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_cs200a_back_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_cs200a_back_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_cs200a_back_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_cs200a_back_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_cs200a_back_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_cs200a_back_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_cs200a_back_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_cs200a_back_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_cs200a_back_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_cs200a_back_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_cs200a_back_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_cs200a_back
	ui->main_screen_label_cs200a_back = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_cs200a_back, "8.5cm");
	lv_label_set_long_mode(ui->main_screen_label_cs200a_back, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_cs200a_back, 350, 128);
	lv_obj_set_size(ui->main_screen_label_cs200a_back, 100, 32);

	//Write style for main_screen_label_cs200a_back, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_cs200a_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_cs200a_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_cs200a_back, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_cs200a_back, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_cs200a_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_cs200a_back, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_cs200a_back, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_cs200a_back, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_cs200a_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_cs200a_back, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_cs200a_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_cs200a_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_cs200a_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_cs200a_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_remote_text
	ui->main_screen_label_remote_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_remote_text, "遥控模式：");
	lv_label_set_long_mode(ui->main_screen_label_remote_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_remote_text, 0, 160);
	lv_obj_set_size(ui->main_screen_label_remote_text, 200, 32);

	//Write style for main_screen_label_remote_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_remote_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_remote_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_remote_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_remote_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_remote_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_remote_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_remote_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_remote_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_remote_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_remote_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_remote_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_remote_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_remote_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_remote_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_remote
	ui->main_screen_label_remote = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_remote, "串口遥控");
	lv_label_set_long_mode(ui->main_screen_label_remote, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_remote, 100, 160);
	lv_obj_set_size(ui->main_screen_label_remote, 100, 32);

	//Write style for main_screen_label_remote, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_remote, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_remote, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_remote, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_remote, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_remote, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_remote, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_remote, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_remote, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_remote, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_remote, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_remote, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_remote, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_remote, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_remote, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_light_pwm_text
	ui->main_screen_label_light_pwm_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_light_pwm_text, "路灯亮度：");
	lv_label_set_long_mode(ui->main_screen_label_light_pwm_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_light_pwm_text, 251, 160);
	lv_obj_set_size(ui->main_screen_label_light_pwm_text, 200, 32);

	//Write style for main_screen_label_light_pwm_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_light_pwm_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_light_pwm_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_light_pwm_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_light_pwm_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_light_pwm_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_light_pwm_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_light_pwm_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_light_pwm_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_light_pwm_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_light_pwm_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_light_pwm_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_light_pwm_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_light_pwm_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_light_pwm_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_light_pwm
	ui->main_screen_label_light_pwm = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_light_pwm, "0%");
	lv_label_set_long_mode(ui->main_screen_label_light_pwm, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_light_pwm, 350, 160);
	lv_obj_set_size(ui->main_screen_label_light_pwm, 100, 32);

	//Write style for main_screen_label_light_pwm, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_light_pwm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_light_pwm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_light_pwm, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_light_pwm, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_light_pwm, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_light_pwm, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_light_pwm, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_light_pwm, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_light_pwm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_light_pwm, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_light_pwm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_light_pwm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_light_pwm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_light_pwm, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_canvas_main_lidar
	ui->main_screen_canvas_main_lidar = lv_canvas_create(ui->main_screen_tabview_tab_1);
//	static lv_color_t buf_main_screen_canvas_main_lidar[300*300*4];
//	lv_canvas_set_buffer(ui->main_screen_canvas_main_lidar, buf_main_screen_canvas_main_lidar, 300, 300, LV_IMG_CF_TRUE_COLOR_ALPHA);
	lv_canvas_fill_bg(ui->main_screen_canvas_main_lidar, lv_color_hex(0xffffff), 255);
	lv_obj_set_pos(ui->main_screen_canvas_main_lidar, 450, 50);
	lv_obj_set_size(ui->main_screen_canvas_main_lidar, 300, 300);
	lv_obj_set_scrollbar_mode(ui->main_screen_canvas_main_lidar, LV_SCROLLBAR_MODE_OFF);

	//Write codes main_screen_label_servo_text
	ui->main_screen_label_servo_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_servo_text, "舵机信息（云台/机械臂）");
	lv_label_set_long_mode(ui->main_screen_label_servo_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_servo_text, 0, 200);
	lv_obj_set_size(ui->main_screen_label_servo_text, 270, 32);

	//Write style for main_screen_label_servo_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_servo_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_servo_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_servo_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_servo_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_servo_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_servo_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_servo_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_servo_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_servo_text, 85, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_label_servo_text, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_label_servo_text, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_servo_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_servo_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_servo_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_servo_text, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_servo_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_btn_usb_mode
	ui->main_screen_btn_usb_mode = lv_btn_create(ui->main_screen_tabview_tab_1);
	ui->main_screen_btn_usb_mode_label = lv_label_create(ui->main_screen_btn_usb_mode);
	lv_label_set_text(ui->main_screen_btn_usb_mode_label, "U盘模式");
	lv_label_set_long_mode(ui->main_screen_btn_usb_mode_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->main_screen_btn_usb_mode_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->main_screen_btn_usb_mode, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->main_screen_btn_usb_mode_label, LV_PCT(100));
	lv_obj_set_pos(ui->main_screen_btn_usb_mode, 450, 0);
	lv_obj_set_size(ui->main_screen_btn_usb_mode, 80, 32);

	//Write style for main_screen_btn_usb_mode, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_btn_usb_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_btn_usb_mode, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_btn_usb_mode, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_btn_usb_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_btn_usb_mode, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_btn_usb_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_btn_usb_mode, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_btn_usb_mode, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_btn_usb_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_btn_usb_mode, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_canvas_servo_action
	ui->main_screen_canvas_servo_action = lv_canvas_create(ui->main_screen_tabview_tab_1);
//	static lv_color_t buf_main_screen_canvas_servo_action[150*200*4];
//	lv_canvas_set_buffer(ui->main_screen_canvas_servo_action, buf_main_screen_canvas_servo_action, 150, 200, LV_IMG_CF_TRUE_COLOR_ALPHA);
	lv_canvas_fill_bg(ui->main_screen_canvas_servo_action, lv_color_hex(0xffffff), 255);
	lv_obj_set_pos(ui->main_screen_canvas_servo_action, 280, 200);
	lv_obj_set_size(ui->main_screen_canvas_servo_action, 150, 200);
	lv_obj_set_scrollbar_mode(ui->main_screen_canvas_servo_action, LV_SCROLLBAR_MODE_OFF);

	//Write codes main_screen_btn_stop_mode
	ui->main_screen_btn_stop_mode = lv_btn_create(ui->main_screen_tabview_tab_1);
	ui->main_screen_btn_stop_mode_label = lv_label_create(ui->main_screen_btn_stop_mode);
	lv_label_set_text(ui->main_screen_btn_stop_mode_label, "停止模式");
	lv_label_set_long_mode(ui->main_screen_btn_stop_mode_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->main_screen_btn_stop_mode_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->main_screen_btn_stop_mode, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->main_screen_btn_stop_mode_label, LV_PCT(100));
	lv_obj_set_pos(ui->main_screen_btn_stop_mode, 450, 360);
	lv_obj_set_size(ui->main_screen_btn_stop_mode, 80, 32);

	//Write style for main_screen_btn_stop_mode, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_btn_stop_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_btn_stop_mode, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_btn_stop_mode, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_btn_stop_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_btn_stop_mode, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_btn_stop_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_btn_stop_mode, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_btn_stop_mode, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_btn_stop_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_btn_stop_mode, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_btn_remote_mode
	ui->main_screen_btn_remote_mode = lv_btn_create(ui->main_screen_tabview_tab_1);
	ui->main_screen_btn_remote_mode_label = lv_label_create(ui->main_screen_btn_remote_mode);
	lv_label_set_text(ui->main_screen_btn_remote_mode_label, "遥控模式");
	lv_label_set_long_mode(ui->main_screen_btn_remote_mode_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->main_screen_btn_remote_mode_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->main_screen_btn_remote_mode, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->main_screen_btn_remote_mode_label, LV_PCT(100));
	lv_obj_set_pos(ui->main_screen_btn_remote_mode, 560, 360);
	lv_obj_set_size(ui->main_screen_btn_remote_mode, 80, 32);

	//Write style for main_screen_btn_remote_mode, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_btn_remote_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_btn_remote_mode, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_btn_remote_mode, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_btn_remote_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_btn_remote_mode, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_btn_remote_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_btn_remote_mode, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_btn_remote_mode, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_btn_remote_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_btn_remote_mode, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_btn_avoidance_mode
	ui->main_screen_btn_avoidance_mode = lv_btn_create(ui->main_screen_tabview_tab_1);
	ui->main_screen_btn_avoidance_mode_label = lv_label_create(ui->main_screen_btn_avoidance_mode);
	lv_label_set_text(ui->main_screen_btn_avoidance_mode_label, "避障模式");
	lv_label_set_long_mode(ui->main_screen_btn_avoidance_mode_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->main_screen_btn_avoidance_mode_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->main_screen_btn_avoidance_mode, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->main_screen_btn_avoidance_mode_label, LV_PCT(100));
	lv_obj_set_pos(ui->main_screen_btn_avoidance_mode, 670, 360);
	lv_obj_set_size(ui->main_screen_btn_avoidance_mode, 80, 32);

	//Write style for main_screen_btn_avoidance_mode, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_btn_avoidance_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_btn_avoidance_mode, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_btn_avoidance_mode, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_btn_avoidance_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_btn_avoidance_mode, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_btn_avoidance_mode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_btn_avoidance_mode, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_btn_avoidance_mode, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_btn_avoidance_mode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_btn_avoidance_mode, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_servo1_angle_text
	ui->main_screen_label_servo1_angle_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_servo1_angle_text, "舵机1角度：");
	lv_label_set_long_mode(ui->main_screen_label_servo1_angle_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_servo1_angle_text, 0, 232);
	lv_obj_set_size(ui->main_screen_label_servo1_angle_text, 200, 32);

	//Write style for main_screen_label_servo1_angle_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_servo1_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_servo1_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_servo1_angle_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_servo1_angle_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_servo1_angle_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_servo1_angle_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_servo1_angle_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_servo1_angle_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_servo1_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_servo1_angle_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_servo1_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_servo1_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_servo1_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_servo1_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_servo2_angle_text
	ui->main_screen_label_servo2_angle_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_servo2_angle_text, "舵机2角度：");
	lv_label_set_long_mode(ui->main_screen_label_servo2_angle_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_servo2_angle_text, 0, 264);
	lv_obj_set_size(ui->main_screen_label_servo2_angle_text, 262, 32);

	//Write style for main_screen_label_servo2_angle_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_servo2_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_servo2_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_servo2_angle_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_servo2_angle_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_servo2_angle_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_servo2_angle_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_servo2_angle_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_servo2_angle_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_servo2_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_servo2_angle_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_servo2_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_servo2_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_servo2_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_servo2_angle_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_servo1_angle
	ui->main_screen_label_servo1_angle = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_servo1_angle, "7.5度");
	lv_label_set_long_mode(ui->main_screen_label_servo1_angle, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_servo1_angle, 100, 232);
	lv_obj_set_size(ui->main_screen_label_servo1_angle, 100, 32);

	//Write style for main_screen_label_servo1_angle, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_servo1_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_servo1_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_servo1_angle, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_servo1_angle, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_servo1_angle, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_servo1_angle, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_servo1_angle, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_servo1_angle, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_servo1_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_servo1_angle, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_servo1_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_servo1_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_servo1_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_servo1_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_servo2_angle
	ui->main_screen_label_servo2_angle = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_servo2_angle, "7.5度");
	lv_label_set_long_mode(ui->main_screen_label_servo2_angle, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_servo2_angle, 100, 264);
	lv_obj_set_size(ui->main_screen_label_servo2_angle, 100, 32);

	//Write style for main_screen_label_servo2_angle, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_servo2_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_servo2_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_servo2_angle, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_servo2_angle, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_servo2_angle, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_servo2_angle, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_servo2_angle, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_servo2_angle, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_servo2_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_servo2_angle, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_servo2_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_servo2_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_servo2_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_servo2_angle, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_info_text
	ui->main_screen_label_info_text = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_info_text, "程序信息");
	lv_label_set_long_mode(ui->main_screen_label_info_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_info_text, 0, 300);
	lv_obj_set_size(ui->main_screen_label_info_text, 270, 32);

	//Write style for main_screen_label_info_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_info_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_info_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_info_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_info_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_info_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_info_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_info_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_info_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_info_text, 85, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_label_info_text, lv_color_hex(0x2FDAAE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_label_info_text, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_info_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_info_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_info_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_info_text, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_info_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_info_1
	ui->main_screen_label_info_1 = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_info_1, "信息1：");
	lv_label_set_long_mode(ui->main_screen_label_info_1, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_info_1, 0, 332);
	lv_obj_set_size(ui->main_screen_label_info_1, 200, 32);

	//Write style for main_screen_label_info_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_info_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_info_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_info_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_info_1, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_info_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_info_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_info_1, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_info_1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_info_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_info_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_info_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_info_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_info_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_info_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_info_2
	ui->main_screen_label_info_2 = lv_label_create(ui->main_screen_tabview_tab_1);
	lv_label_set_text(ui->main_screen_label_info_2, "信息2：");
	lv_label_set_long_mode(ui->main_screen_label_info_2, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_info_2, 1, 364);
	lv_obj_set_size(ui->main_screen_label_info_2, 200, 32);

	//Write style for main_screen_label_info_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_info_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_info_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_info_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_info_2, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_info_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_info_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_info_2, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_info_2, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_info_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_info_2, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_info_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_info_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_info_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_info_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes 小车地图
	ui->main_screen_tabview_tab_2 = lv_tabview_add_tab(ui->main_screen_tabview,"小车地图");
	lv_obj_t * main_screen_tabview_tab_2_label = lv_label_create(ui->main_screen_tabview_tab_2);
	lv_label_set_text(main_screen_tabview_tab_2_label, "");

	//Write codes main_screen_canvas_main_map
	ui->main_screen_canvas_main_map = lv_canvas_create(ui->main_screen_tabview_tab_2);
//	static lv_color_t buf_main_screen_canvas_main_map[760*350*4];
//	lv_canvas_set_buffer(ui->main_screen_canvas_main_map, buf_main_screen_canvas_main_map, 760, 350, LV_IMG_CF_TRUE_COLOR_ALPHA);
	lv_canvas_fill_bg(ui->main_screen_canvas_main_map, lv_color_hex(0xffffff), 255);
	lv_obj_set_pos(ui->main_screen_canvas_main_map, 0, 0);
	lv_obj_set_size(ui->main_screen_canvas_main_map, 760, 350);
	lv_obj_set_scrollbar_mode(ui->main_screen_canvas_main_map, LV_SCROLLBAR_MODE_OFF);

	//Write codes main_screen_btn_create_map
	ui->main_screen_btn_create_map = lv_btn_create(ui->main_screen_tabview_tab_2);
	ui->main_screen_btn_create_map_label = lv_label_create(ui->main_screen_btn_create_map);
	lv_label_set_text(ui->main_screen_btn_create_map_label, "建立地图");
	lv_label_set_long_mode(ui->main_screen_btn_create_map_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->main_screen_btn_create_map_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->main_screen_btn_create_map, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->main_screen_btn_create_map_label, LV_PCT(100));
	lv_obj_set_pos(ui->main_screen_btn_create_map, 680, 360);
	lv_obj_set_size(ui->main_screen_btn_create_map, 80, 32);

	//Write style for main_screen_btn_create_map, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_btn_create_map, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_btn_create_map, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_btn_create_map, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_btn_create_map, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_btn_create_map, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_btn_create_map, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_btn_create_map, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_btn_create_map, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_btn_create_map, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_btn_create_map, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_btn_set_pos_point
	ui->main_screen_btn_set_pos_point = lv_btn_create(ui->main_screen_tabview_tab_2);
	ui->main_screen_btn_set_pos_point_label = lv_label_create(ui->main_screen_btn_set_pos_point);
	lv_label_set_text(ui->main_screen_btn_set_pos_point_label, "设置定位点");
	lv_label_set_long_mode(ui->main_screen_btn_set_pos_point_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->main_screen_btn_set_pos_point_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->main_screen_btn_set_pos_point, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->main_screen_btn_set_pos_point_label, LV_PCT(100));
	lv_obj_set_pos(ui->main_screen_btn_set_pos_point, 0, 360);
	lv_obj_set_size(ui->main_screen_btn_set_pos_point, 100, 32);

	//Write style for main_screen_btn_set_pos_point, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_btn_set_pos_point, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_btn_set_pos_point, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_btn_set_pos_point, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->main_screen_btn_set_pos_point, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_btn_set_pos_point, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_btn_set_pos_point, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_btn_set_pos_point, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_btn_set_pos_point, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_btn_set_pos_point, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_btn_set_pos_point, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_pos_text
	ui->main_screen_label_pos_text = lv_label_create(ui->main_screen_tabview_tab_2);
	lv_label_set_text(ui->main_screen_label_pos_text, "小车定位：");
	lv_label_set_long_mode(ui->main_screen_label_pos_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_pos_text, 115, 360);
	lv_obj_set_size(ui->main_screen_label_pos_text, 200, 32);

	//Write style for main_screen_label_pos_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_pos_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_pos_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_pos_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_pos_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_pos_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_pos_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_pos_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_pos_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_pos_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_pos_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_pos_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_pos_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_pos_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_pos_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_pos
	ui->main_screen_label_pos = lv_label_create(ui->main_screen_tabview_tab_2);
	lv_label_set_text(ui->main_screen_label_pos, "X=0m,Y=0m");
	lv_label_set_long_mode(ui->main_screen_label_pos, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_pos, 200, 360);
	lv_obj_set_size(ui->main_screen_label_pos, 300, 32);

	//Write style for main_screen_label_pos, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_pos, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_pos, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_pos, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_pos, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_pos, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_pos, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_pos, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_pos, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_pos, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_pos, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_pos, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_pos, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_pos, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_pos, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//The custom code of main_screen.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->main_screen);

	//Init events for screen.
	events_init_main_screen(ui);
}
