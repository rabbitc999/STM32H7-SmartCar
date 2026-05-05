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

void setup_scr_menu_screen(lv_ui *ui)
{
	//Write codes menu_screen
	ui->menu_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->menu_screen, 800, 480);
	lv_obj_set_scrollbar_mode(ui->menu_screen, LV_SCROLLBAR_MODE_OFF);

	//Write style for menu_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_tabview_menu
	ui->menu_screen_tabview_menu = lv_tabview_create(ui->menu_screen, LV_DIR_TOP, 45);
	lv_obj_set_pos(ui->menu_screen_tabview_menu, 0, 60);
	lv_obj_set_size(ui->menu_screen_tabview_menu, 800, 420);
	lv_obj_set_scrollbar_mode(ui->menu_screen_tabview_menu, LV_SCROLLBAR_MODE_OFF);

	//Write style for menu_screen_tabview_menu, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_tabview_menu, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_tabview_menu, lv_color_hex(0xf2f2f2), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_tabview_menu, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_tabview_menu, lv_color_hex(0x4d4d4d), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_tabview_menu, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_tabview_menu, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_tabview_menu, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_tabview_menu, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_tabview_menu, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_tabview_menu, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_tabview_menu, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_tabview_menu_extra_btnm_main_default
	static lv_style_t style_menu_screen_tabview_menu_extra_btnm_main_default;
	ui_init_style(&style_menu_screen_tabview_menu_extra_btnm_main_default);
	
	lv_style_set_bg_opa(&style_menu_screen_tabview_menu_extra_btnm_main_default, 80);
	lv_style_set_bg_color(&style_menu_screen_tabview_menu_extra_btnm_main_default, lv_color_hex(0xEEEEEE));
	lv_style_set_bg_grad_dir(&style_menu_screen_tabview_menu_extra_btnm_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_tabview_menu_extra_btnm_main_default, 0);
	lv_style_set_radius(&style_menu_screen_tabview_menu_extra_btnm_main_default, 0);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->menu_screen_tabview_menu), &style_menu_screen_tabview_menu_extra_btnm_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_tabview_menu_extra_btnm_items_default
	static lv_style_t style_menu_screen_tabview_menu_extra_btnm_items_default;
	ui_init_style(&style_menu_screen_tabview_menu_extra_btnm_items_default);
	
	lv_style_set_text_color(&style_menu_screen_tabview_menu_extra_btnm_items_default, lv_color_hex(0x4d4d4d));
	lv_style_set_text_font(&style_menu_screen_tabview_menu_extra_btnm_items_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_tabview_menu_extra_btnm_items_default, 255);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->menu_screen_tabview_menu), &style_menu_screen_tabview_menu_extra_btnm_items_default, LV_PART_ITEMS|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_tabview_menu_extra_btnm_items_checked
	static lv_style_t style_menu_screen_tabview_menu_extra_btnm_items_checked;
	ui_init_style(&style_menu_screen_tabview_menu_extra_btnm_items_checked);
	
	lv_style_set_text_color(&style_menu_screen_tabview_menu_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_text_font(&style_menu_screen_tabview_menu_extra_btnm_items_checked, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_tabview_menu_extra_btnm_items_checked, 255);
	lv_style_set_border_width(&style_menu_screen_tabview_menu_extra_btnm_items_checked, 4);
	lv_style_set_border_opa(&style_menu_screen_tabview_menu_extra_btnm_items_checked, 255);
	lv_style_set_border_color(&style_menu_screen_tabview_menu_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_border_side(&style_menu_screen_tabview_menu_extra_btnm_items_checked, LV_BORDER_SIDE_BOTTOM);
	lv_style_set_radius(&style_menu_screen_tabview_menu_extra_btnm_items_checked, 0);
	lv_style_set_bg_opa(&style_menu_screen_tabview_menu_extra_btnm_items_checked, 60);
	lv_style_set_bg_color(&style_menu_screen_tabview_menu_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_tabview_menu_extra_btnm_items_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->menu_screen_tabview_menu), &style_menu_screen_tabview_menu_extra_btnm_items_checked, LV_PART_ITEMS|LV_STATE_CHECKED);

	//Write codes 运动调试
	ui->menu_screen_tabview_menu_tab_1 = lv_tabview_add_tab(ui->menu_screen_tabview_menu,"运动调试");
	lv_obj_t * menu_screen_tabview_menu_tab_1_label = lv_label_create(ui->menu_screen_tabview_menu_tab_1);
	lv_label_set_text(menu_screen_tabview_menu_tab_1_label, "");

	//Write codes menu_screen_btn_move_save
	ui->menu_screen_btn_move_save = lv_btn_create(ui->menu_screen_tabview_menu_tab_1);
	ui->menu_screen_btn_move_save_label = lv_label_create(ui->menu_screen_btn_move_save);
	lv_label_set_text(ui->menu_screen_btn_move_save_label, "保存配置");
	lv_label_set_long_mode(ui->menu_screen_btn_move_save_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->menu_screen_btn_move_save_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->menu_screen_btn_move_save, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->menu_screen_btn_move_save_label, LV_PCT(100));
	lv_obj_set_pos(ui->menu_screen_btn_move_save, 0, 310);
	lv_obj_set_size(ui->menu_screen_btn_move_save, 100, 32);

	//Write style for menu_screen_btn_move_save, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_btn_move_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_btn_move_save, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_btn_move_save, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_btn_move_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_btn_move_save, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_btn_move_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_btn_move_save, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_btn_move_save, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_btn_move_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_btn_move_save, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_tabview_move
	ui->menu_screen_tabview_move = lv_tabview_create(ui->menu_screen_tabview_menu_tab_1, LV_DIR_LEFT, 200);
	lv_obj_set_pos(ui->menu_screen_tabview_move, 0, 0);
	lv_obj_set_size(ui->menu_screen_tabview_move, 760, 300);
	lv_obj_set_scrollbar_mode(ui->menu_screen_tabview_move, LV_SCROLLBAR_MODE_OFF);

	//Write style for menu_screen_tabview_move, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_tabview_move, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_tabview_move, lv_color_hex(0xe4e4e4), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_tabview_move, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_tabview_move, lv_color_hex(0x4d4d4d), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_tabview_move, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_tabview_move, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_tabview_move, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_tabview_move, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_tabview_move, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_tabview_move, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_tabview_move, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_tabview_move_extra_btnm_main_default
	static lv_style_t style_menu_screen_tabview_move_extra_btnm_main_default;
	ui_init_style(&style_menu_screen_tabview_move_extra_btnm_main_default);
	
	lv_style_set_bg_opa(&style_menu_screen_tabview_move_extra_btnm_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_tabview_move_extra_btnm_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_tabview_move_extra_btnm_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_tabview_move_extra_btnm_main_default, 0);
	lv_style_set_radius(&style_menu_screen_tabview_move_extra_btnm_main_default, 0);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->menu_screen_tabview_move), &style_menu_screen_tabview_move_extra_btnm_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_tabview_move_extra_btnm_items_default
	static lv_style_t style_menu_screen_tabview_move_extra_btnm_items_default;
	ui_init_style(&style_menu_screen_tabview_move_extra_btnm_items_default);
	
	lv_style_set_text_color(&style_menu_screen_tabview_move_extra_btnm_items_default, lv_color_hex(0x4d4d4d));
	lv_style_set_text_font(&style_menu_screen_tabview_move_extra_btnm_items_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_tabview_move_extra_btnm_items_default, 255);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->menu_screen_tabview_move), &style_menu_screen_tabview_move_extra_btnm_items_default, LV_PART_ITEMS|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_tabview_move_extra_btnm_items_checked
	static lv_style_t style_menu_screen_tabview_move_extra_btnm_items_checked;
	ui_init_style(&style_menu_screen_tabview_move_extra_btnm_items_checked);
	
	lv_style_set_text_color(&style_menu_screen_tabview_move_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_text_font(&style_menu_screen_tabview_move_extra_btnm_items_checked, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_tabview_move_extra_btnm_items_checked, 255);
	lv_style_set_border_width(&style_menu_screen_tabview_move_extra_btnm_items_checked, 4);
	lv_style_set_border_opa(&style_menu_screen_tabview_move_extra_btnm_items_checked, 255);
	lv_style_set_border_color(&style_menu_screen_tabview_move_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_border_side(&style_menu_screen_tabview_move_extra_btnm_items_checked, LV_BORDER_SIDE_BOTTOM);
	lv_style_set_radius(&style_menu_screen_tabview_move_extra_btnm_items_checked, 0);
	lv_style_set_bg_opa(&style_menu_screen_tabview_move_extra_btnm_items_checked, 60);
	lv_style_set_bg_color(&style_menu_screen_tabview_move_extra_btnm_items_checked, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_tabview_move_extra_btnm_items_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_tabview_get_tab_btns(ui->menu_screen_tabview_move), &style_menu_screen_tabview_move_extra_btnm_items_checked, LV_PART_ITEMS|LV_STATE_CHECKED);

	//Write codes X方向位置环
	ui->menu_screen_tabview_move_tab_1 = lv_tabview_add_tab(ui->menu_screen_tabview_move,"X方向位置环");
	lv_obj_t * menu_screen_tabview_move_tab_1_label = lv_label_create(ui->menu_screen_tabview_move_tab_1);
	lv_label_set_text(menu_screen_tabview_move_tab_1_label, "");

	//Write codes menu_screen_spinbox_loc_x_kp
	ui->menu_screen_spinbox_loc_x_kp = lv_spinbox_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_kp, 145, 0);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_x_kp, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_x_kp, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_x_kp, 4, 2);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_x_kp, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_x_kp_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_x_kp);
	ui->menu_screen_spinbox_loc_x_kp_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_kp_btn, menu_screen_spinbox_loc_x_kp_h, menu_screen_spinbox_loc_x_kp_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_kp_btn, ui->menu_screen_spinbox_loc_x_kp, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_kp_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_kp_btn, lv_menu_screen_spinbox_loc_x_kp_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_x_kp_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_kp_btn_minus, menu_screen_spinbox_loc_x_kp_h, menu_screen_spinbox_loc_x_kp_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_kp_btn_minus, ui->menu_screen_spinbox_loc_x_kp, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_kp_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_kp_btn_minus, lv_menu_screen_spinbox_loc_x_kp_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_kp, 145, 0);

	//Write style for menu_screen_spinbox_loc_x_kp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_kp, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_kp, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_x_kp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_x_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_x_kp, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_x_kp, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_x_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_x_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_x_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_x_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_kp, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_kp, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_x_kp, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_x_kp, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_kp, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_kp, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_kp, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_kp, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_kp, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_kp, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_kp_btn, &style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_kp_btn_minus, &style_menu_screen_spinbox_loc_x_kp_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_x_ki
	ui->menu_screen_spinbox_loc_x_ki = lv_spinbox_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_ki, 145, 50);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_x_ki, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_x_ki, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_x_ki, 4, 2);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_x_ki, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_x_ki_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_x_ki);
	ui->menu_screen_spinbox_loc_x_ki_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_ki_btn, menu_screen_spinbox_loc_x_ki_h, menu_screen_spinbox_loc_x_ki_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_ki_btn, ui->menu_screen_spinbox_loc_x_ki, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_ki_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_ki_btn, lv_menu_screen_spinbox_loc_x_ki_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_x_ki_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_ki_btn_minus, menu_screen_spinbox_loc_x_ki_h, menu_screen_spinbox_loc_x_ki_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_ki_btn_minus, ui->menu_screen_spinbox_loc_x_ki, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_ki_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_ki_btn_minus, lv_menu_screen_spinbox_loc_x_ki_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_ki, 145, 50);

	//Write style for menu_screen_spinbox_loc_x_ki, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_ki, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_ki, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_x_ki, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_x_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_x_ki, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_x_ki, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_x_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_x_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_x_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_x_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_ki, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_ki, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_x_ki, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_x_ki, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_ki, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_ki, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_ki, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_ki, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_ki, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_ki, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_ki_btn, &style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_ki_btn_minus, &style_menu_screen_spinbox_loc_x_ki_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_x_kd
	ui->menu_screen_spinbox_loc_x_kd = lv_spinbox_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_kd, 145, 100);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_x_kd, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_x_kd, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_x_kd, 4, 2);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_x_kd, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_x_kd_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_x_kd);
	ui->menu_screen_spinbox_loc_x_kd_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_kd_btn, menu_screen_spinbox_loc_x_kd_h, menu_screen_spinbox_loc_x_kd_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_kd_btn, ui->menu_screen_spinbox_loc_x_kd, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_kd_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_kd_btn, lv_menu_screen_spinbox_loc_x_kd_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_x_kd_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_kd_btn_minus, menu_screen_spinbox_loc_x_kd_h, menu_screen_spinbox_loc_x_kd_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_kd_btn_minus, ui->menu_screen_spinbox_loc_x_kd, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_kd_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_kd_btn_minus, lv_menu_screen_spinbox_loc_x_kd_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_kd, 145, 100);

	//Write style for menu_screen_spinbox_loc_x_kd, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_kd, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_kd, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_x_kd, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_x_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_x_kd, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_x_kd, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_x_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_x_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_x_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_x_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_kd, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_kd, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_x_kd, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_x_kd, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_kd, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_kd, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_kd, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_kd, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_kd, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_kd, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_kd_btn, &style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_kd_btn_minus, &style_menu_screen_spinbox_loc_x_kd_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_x_kp
	ui->menu_screen_label_loc_x_kp = lv_label_create(ui->menu_screen_tabview_move_tab_1);
	lv_label_set_text(ui->menu_screen_label_loc_x_kp, "Kp:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_x_kp, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_x_kp, 0, 0);
	lv_obj_set_size(ui->menu_screen_label_loc_x_kp, 59, 40);

	//Write style for menu_screen_label_loc_x_kp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_x_kp, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_x_kp, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_x_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_x_kp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_x_kp, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_x_kp, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_x_kp, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_x_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_x_ki
	ui->menu_screen_label_loc_x_ki = lv_label_create(ui->menu_screen_tabview_move_tab_1);
	lv_label_set_text(ui->menu_screen_label_loc_x_ki, "Ki:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_x_ki, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_x_ki, 0, 50);
	lv_obj_set_size(ui->menu_screen_label_loc_x_ki, 59, 40);

	//Write style for menu_screen_label_loc_x_ki, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_x_ki, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_x_ki, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_x_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_x_ki, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_x_ki, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_x_ki, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_x_ki, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_x_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_x_kd
	ui->menu_screen_label_loc_x_kd = lv_label_create(ui->menu_screen_tabview_move_tab_1);
	lv_label_set_text(ui->menu_screen_label_loc_x_kd, "Kd:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_x_kd, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_x_kd, 0, 101);
	lv_obj_set_size(ui->menu_screen_label_loc_x_kd, 59, 40);

	//Write style for menu_screen_label_loc_x_kd, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_x_kd, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_x_kd, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_x_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_x_kd, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_x_kd, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_x_kd, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_x_kd, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_x_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_x_int_limit
	ui->menu_screen_label_loc_x_int_limit = lv_label_create(ui->menu_screen_tabview_move_tab_1);
	lv_label_set_text(ui->menu_screen_label_loc_x_int_limit, "积分限幅:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_x_int_limit, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_x_int_limit, 0, 201);
	lv_obj_set_size(ui->menu_screen_label_loc_x_int_limit, 90, 40);

	//Write style for menu_screen_label_loc_x_int_limit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_x_int_limit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_x_int_limit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_x_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_x_int_limit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_x_int_limit, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_x_int_limit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_x_int_limit, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_x_output_lilit
	ui->menu_screen_label_loc_x_output_lilit = lv_label_create(ui->menu_screen_tabview_move_tab_1);
	lv_label_set_text(ui->menu_screen_label_loc_x_output_lilit, "输出限幅:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_x_output_lilit, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_x_output_lilit, 0, 151);
	lv_obj_set_size(ui->menu_screen_label_loc_x_output_lilit, 90, 40);

	//Write style for menu_screen_label_loc_x_output_lilit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_x_output_lilit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_x_output_lilit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_x_output_lilit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_x_output_lilit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_x_output_lilit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_x_output_lilit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_x_output_lilit, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_x_output_lilit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_x_output_lilit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_x_output_lilit, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_x_output_lilit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_x_output_lilit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_x_output_lilit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_x_output_lilit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_x_output_limit
	ui->menu_screen_spinbox_loc_x_output_limit = lv_spinbox_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_output_limit, 145, 150);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_x_output_limit, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_x_output_limit, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_x_output_limit, 4, 4);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_x_output_limit, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_x_output_limit_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_x_output_limit);
	ui->menu_screen_spinbox_loc_x_output_limit_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_output_limit_btn, menu_screen_spinbox_loc_x_output_limit_h, menu_screen_spinbox_loc_x_output_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_output_limit_btn, ui->menu_screen_spinbox_loc_x_output_limit, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_output_limit_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_output_limit_btn, lv_menu_screen_spinbox_loc_x_output_limit_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_x_output_limit_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_output_limit_btn_minus, menu_screen_spinbox_loc_x_output_limit_h, menu_screen_spinbox_loc_x_output_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_output_limit_btn_minus, ui->menu_screen_spinbox_loc_x_output_limit, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_output_limit_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_output_limit_btn_minus, lv_menu_screen_spinbox_loc_x_output_limit_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_output_limit, 145, 150);

	//Write style for menu_screen_spinbox_loc_x_output_limit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_output_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_output_limit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_output_limit, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_x_output_limit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_x_output_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_x_output_limit, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_x_output_limit, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_x_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_x_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_x_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_x_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_output_limit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_output_limit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_output_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_x_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_x_output_limit, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_x_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_x_output_limit, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_output_limit, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_output_limit, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_output_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_output_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_output_limit, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_output_limit, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_output_limit_btn, &style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_output_limit_btn_minus, &style_menu_screen_spinbox_loc_x_output_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_x_int_limit
	ui->menu_screen_spinbox_loc_x_int_limit = lv_spinbox_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_int_limit, 145, 200);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_x_int_limit, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_x_int_limit, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_x_int_limit, 4, 4);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_x_int_limit, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_x_int_limit_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_x_int_limit);
	ui->menu_screen_spinbox_loc_x_int_limit_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_int_limit_btn, menu_screen_spinbox_loc_x_int_limit_h, menu_screen_spinbox_loc_x_int_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_int_limit_btn, ui->menu_screen_spinbox_loc_x_int_limit, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_int_limit_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_int_limit_btn, lv_menu_screen_spinbox_loc_x_int_limit_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_x_int_limit_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_1);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_x_int_limit_btn_minus, menu_screen_spinbox_loc_x_int_limit_h, menu_screen_spinbox_loc_x_int_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_x_int_limit_btn_minus, ui->menu_screen_spinbox_loc_x_int_limit, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_x_int_limit_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_int_limit_btn_minus, lv_menu_screen_spinbox_loc_x_int_limit_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_x_int_limit, 145, 200);

	//Write style for menu_screen_spinbox_loc_x_int_limit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_int_limit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_int_limit, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_x_int_limit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_x_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_x_int_limit, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_x_int_limit, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_x_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_x_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_x_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_x_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_int_limit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_int_limit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_x_int_limit, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_x_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_x_int_limit, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_x_int_limit, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_x_int_limit, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_x_int_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_x_int_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_x_int_limit, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_x_int_limit, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_int_limit_btn, &style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_x_int_limit_btn_minus, &style_menu_screen_spinbox_loc_x_int_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes Y方向位置环
	ui->menu_screen_tabview_move_tab_2 = lv_tabview_add_tab(ui->menu_screen_tabview_move,"Y方向位置环");
	lv_obj_t * menu_screen_tabview_move_tab_2_label = lv_label_create(ui->menu_screen_tabview_move_tab_2);
	lv_label_set_text(menu_screen_tabview_move_tab_2_label, "");

	//Write codes menu_screen_spinbox_loc_y_kp
	ui->menu_screen_spinbox_loc_y_kp = lv_spinbox_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_kp, 145, 0);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_y_kp, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_y_kp, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_y_kp, 4, 2);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_y_kp, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_y_kp_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_y_kp);
	ui->menu_screen_spinbox_loc_y_kp_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_kp_btn, menu_screen_spinbox_loc_y_kp_h, menu_screen_spinbox_loc_y_kp_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_kp_btn, ui->menu_screen_spinbox_loc_y_kp, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_kp_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kp_btn, lv_menu_screen_spinbox_loc_y_kp_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_y_kp_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_kp_btn_minus, menu_screen_spinbox_loc_y_kp_h, menu_screen_spinbox_loc_y_kp_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_kp_btn_minus, ui->menu_screen_spinbox_loc_y_kp, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_kp_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kp_btn_minus, lv_menu_screen_spinbox_loc_y_kp_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_kp, 145, 0);

	//Write style for menu_screen_spinbox_loc_y_kp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_kp, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_kp, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_y_kp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_y_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_y_kp, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_y_kp, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_y_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_y_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_y_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_y_kp, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_kp, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_kp, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_y_kp, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_y_kp, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_kp, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_kp, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_kp, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_kp, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_kp, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_kp, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_kp_btn, &style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_kp_btn_minus, &style_menu_screen_spinbox_loc_y_kp_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_y_ki
	ui->menu_screen_spinbox_loc_y_ki = lv_spinbox_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_ki, 145, 50);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_y_ki, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_y_ki, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_y_ki, 4, 2);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_y_ki, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_y_ki_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_y_ki);
	ui->menu_screen_spinbox_loc_y_ki_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_ki_btn, menu_screen_spinbox_loc_y_ki_h, menu_screen_spinbox_loc_y_ki_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_ki_btn, ui->menu_screen_spinbox_loc_y_ki, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_ki_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_ki_btn, lv_menu_screen_spinbox_loc_y_ki_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_y_ki_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_ki_btn_minus, menu_screen_spinbox_loc_y_ki_h, menu_screen_spinbox_loc_y_ki_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_ki_btn_minus, ui->menu_screen_spinbox_loc_y_ki, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_ki_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_ki_btn_minus, lv_menu_screen_spinbox_loc_y_ki_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_ki, 145, 50);

	//Write style for menu_screen_spinbox_loc_y_ki, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_ki, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_ki, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_y_ki, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_y_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_y_ki, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_y_ki, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_y_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_y_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_y_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_y_ki, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_ki, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_ki, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_y_ki, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_y_ki, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_ki, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_ki, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_ki, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_ki, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_ki, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_ki, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_ki_btn, &style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_ki_btn_minus, &style_menu_screen_spinbox_loc_y_ki_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_y_kd
	ui->menu_screen_spinbox_loc_y_kd = lv_spinbox_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_kd, 145, 100);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_y_kd, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_y_kd, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_y_kd, 4, 2);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_y_kd, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_y_kd_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_y_kd);
	ui->menu_screen_spinbox_loc_y_kd_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_kd_btn, menu_screen_spinbox_loc_y_kd_h, menu_screen_spinbox_loc_y_kd_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_kd_btn, ui->menu_screen_spinbox_loc_y_kd, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_kd_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kd_btn, lv_menu_screen_spinbox_loc_y_kd_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_y_kd_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_kd_btn_minus, menu_screen_spinbox_loc_y_kd_h, menu_screen_spinbox_loc_y_kd_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_kd_btn_minus, ui->menu_screen_spinbox_loc_y_kd, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_kd_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kd_btn_minus, lv_menu_screen_spinbox_loc_y_kd_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_kd, 145, 100);

	//Write style for menu_screen_spinbox_loc_y_kd, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_kd, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_kd, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_y_kd, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_y_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_y_kd, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_y_kd, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_y_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_y_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_y_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_y_kd, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_kd, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_kd, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_y_kd, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_y_kd, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_kd, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_kd, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_kd, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_kd, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_kd, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_kd, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_kd_btn, &style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_kd_btn_minus, &style_menu_screen_spinbox_loc_y_kd_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_y_kp
	ui->menu_screen_label_loc_y_kp = lv_label_create(ui->menu_screen_tabview_move_tab_2);
	lv_label_set_text(ui->menu_screen_label_loc_y_kp, "Kp:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_y_kp, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_y_kp, 0, 0);
	lv_obj_set_size(ui->menu_screen_label_loc_y_kp, 59, 40);

	//Write style for menu_screen_label_loc_y_kp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_y_kp, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_y_kp, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_y_kp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_y_kp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_y_kp, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_y_kp, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_y_kp, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_y_kp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_y_ki
	ui->menu_screen_label_loc_y_ki = lv_label_create(ui->menu_screen_tabview_move_tab_2);
	lv_label_set_text(ui->menu_screen_label_loc_y_ki, "Ki:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_y_ki, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_y_ki, 0, 50);
	lv_obj_set_size(ui->menu_screen_label_loc_y_ki, 59, 40);

	//Write style for menu_screen_label_loc_y_ki, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_y_ki, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_y_ki, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_y_ki, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_y_ki, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_y_ki, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_y_ki, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_y_ki, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_y_ki, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_y_kd
	ui->menu_screen_label_loc_y_kd = lv_label_create(ui->menu_screen_tabview_move_tab_2);
	lv_label_set_text(ui->menu_screen_label_loc_y_kd, "Kd:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_y_kd, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_y_kd, 0, 101);
	lv_obj_set_size(ui->menu_screen_label_loc_y_kd, 59, 40);

	//Write style for menu_screen_label_loc_y_kd, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_y_kd, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_y_kd, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_y_kd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_y_kd, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_y_kd, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_y_kd, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_y_kd, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_y_kd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_y_int_limit
	ui->menu_screen_label_loc_y_int_limit = lv_label_create(ui->menu_screen_tabview_move_tab_2);
	lv_label_set_text(ui->menu_screen_label_loc_y_int_limit, "积分限幅:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_y_int_limit, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_y_int_limit, 0, 201);
	lv_obj_set_size(ui->menu_screen_label_loc_y_int_limit, 90, 40);

	//Write style for menu_screen_label_loc_y_int_limit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_y_int_limit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_y_int_limit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_y_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_y_int_limit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_y_int_limit, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_y_int_limit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_y_int_limit, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_loc_y_output_limit
	ui->menu_screen_label_loc_y_output_limit = lv_label_create(ui->menu_screen_tabview_move_tab_2);
	lv_label_set_text(ui->menu_screen_label_loc_y_output_limit, "输出限幅:");
	lv_label_set_long_mode(ui->menu_screen_label_loc_y_output_limit, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_loc_y_output_limit, 0, 151);
	lv_obj_set_size(ui->menu_screen_label_loc_y_output_limit, 90, 40);

	//Write style for menu_screen_label_loc_y_output_limit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_loc_y_output_limit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_loc_y_output_limit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_loc_y_output_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_loc_y_output_limit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_loc_y_output_limit, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_loc_y_output_limit, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_loc_y_output_limit, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_y_output_limit
	ui->menu_screen_spinbox_loc_y_output_limit = lv_spinbox_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_output_limit, 145, 150);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_y_output_limit, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_y_output_limit, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_y_output_limit, 4, 4);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_y_output_limit, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_y_output_limit_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_y_output_limit);
	ui->menu_screen_spinbox_loc_y_output_limit_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_output_limit_btn, menu_screen_spinbox_loc_y_output_limit_h, menu_screen_spinbox_loc_y_output_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_output_limit_btn, ui->menu_screen_spinbox_loc_y_output_limit, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_output_limit_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_output_limit_btn, lv_menu_screen_spinbox_loc_y_output_limit_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_y_output_limit_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_output_limit_btn_minus, menu_screen_spinbox_loc_y_output_limit_h, menu_screen_spinbox_loc_y_output_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_output_limit_btn_minus, ui->menu_screen_spinbox_loc_y_output_limit, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_output_limit_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_output_limit_btn_minus, lv_menu_screen_spinbox_loc_y_output_limit_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_output_limit, 145, 150);

	//Write style for menu_screen_spinbox_loc_y_output_limit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_output_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_output_limit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_output_limit, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_y_output_limit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_y_output_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_y_output_limit, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_y_output_limit, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_y_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_y_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_y_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_y_output_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_output_limit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_output_limit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_output_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_y_output_limit, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_y_output_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_y_output_limit, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_output_limit, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_output_limit, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_output_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_output_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_output_limit, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_output_limit, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_output_limit_btn, &style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_output_limit_btn_minus, &style_menu_screen_spinbox_loc_y_output_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_loc_y_int_limit
	ui->menu_screen_spinbox_loc_y_int_limit = lv_spinbox_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_int_limit, 145, 200);
	lv_obj_set_width(ui->menu_screen_spinbox_loc_y_int_limit, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_loc_y_int_limit, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_loc_y_int_limit, 4, 4);
	lv_spinbox_set_range(ui->menu_screen_spinbox_loc_y_int_limit, -9999, 9999);
	lv_coord_t menu_screen_spinbox_loc_y_int_limit_h = lv_obj_get_height(ui->menu_screen_spinbox_loc_y_int_limit);
	ui->menu_screen_spinbox_loc_y_int_limit_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_int_limit_btn, menu_screen_spinbox_loc_y_int_limit_h, menu_screen_spinbox_loc_y_int_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_int_limit_btn, ui->menu_screen_spinbox_loc_y_int_limit, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_int_limit_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_int_limit_btn, lv_menu_screen_spinbox_loc_y_int_limit_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_loc_y_int_limit_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_2);
	lv_obj_set_size(ui->menu_screen_spinbox_loc_y_int_limit_btn_minus, menu_screen_spinbox_loc_y_int_limit_h, menu_screen_spinbox_loc_y_int_limit_h);
	lv_obj_align_to(ui->menu_screen_spinbox_loc_y_int_limit_btn_minus, ui->menu_screen_spinbox_loc_y_int_limit, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_loc_y_int_limit_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_int_limit_btn_minus, lv_menu_screen_spinbox_loc_y_int_limit_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_loc_y_int_limit, 145, 200);

	//Write style for menu_screen_spinbox_loc_y_int_limit, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_int_limit, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_int_limit, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_loc_y_int_limit, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_loc_y_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_loc_y_int_limit, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_loc_y_int_limit, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_loc_y_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_loc_y_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_loc_y_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_loc_y_int_limit, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_int_limit, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_int_limit, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_int_limit, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_loc_y_int_limit, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_loc_y_int_limit, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_loc_y_int_limit, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_loc_y_int_limit, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_loc_y_int_limit, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_loc_y_int_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_loc_y_int_limit, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_loc_y_int_limit, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_loc_y_int_limit, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_int_limit_btn, &style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_loc_y_int_limit_btn_minus, &style_menu_screen_spinbox_loc_y_int_limit_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes 里程计融合
	ui->menu_screen_tabview_move_tab_3 = lv_tabview_add_tab(ui->menu_screen_tabview_move,"里程计融合");
	lv_obj_t * menu_screen_tabview_move_tab_3_label = lv_label_create(ui->menu_screen_tabview_move_tab_3);
	lv_label_set_text(menu_screen_tabview_move_tab_3_label, "");

	//Write codes menu_screen_spinbox_location_K1
	ui->menu_screen_spinbox_location_K1 = lv_spinbox_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_pos(ui->menu_screen_spinbox_location_K1, 165, 0);
	lv_obj_set_width(ui->menu_screen_spinbox_location_K1, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_location_K1, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_location_K1, 3, 0);
	lv_spinbox_set_range(ui->menu_screen_spinbox_location_K1, -999, 999);
	lv_coord_t menu_screen_spinbox_location_K1_h = lv_obj_get_height(ui->menu_screen_spinbox_location_K1);
	ui->menu_screen_spinbox_location_K1_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_location_K1_btn, menu_screen_spinbox_location_K1_h, menu_screen_spinbox_location_K1_h);
	lv_obj_align_to(ui->menu_screen_spinbox_location_K1_btn, ui->menu_screen_spinbox_location_K1, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_location_K1_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_location_K1_btn, lv_menu_screen_spinbox_location_K1_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_location_K1_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_location_K1_btn_minus, menu_screen_spinbox_location_K1_h, menu_screen_spinbox_location_K1_h);
	lv_obj_align_to(ui->menu_screen_spinbox_location_K1_btn_minus, ui->menu_screen_spinbox_location_K1, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_location_K1_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_location_K1_btn_minus, lv_menu_screen_spinbox_location_K1_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_location_K1, 165, 0);

	//Write style for menu_screen_spinbox_location_K1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_location_K1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_location_K1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_location_K1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_location_K1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_location_K1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_location_K1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_location_K1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_location_K1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_location_K1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_location_K1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_location_K1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_location_K1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_location_K1, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_location_K1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_location_K1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_location_K1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_location_K1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_location_K1, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_location_K1, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_location_K1, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_location_K1, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_location_K1, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_location_K1, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_location_K1, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_location_K1_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_location_K1_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_location_K1_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_location_K1_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_location_K1_btn, &style_menu_screen_spinbox_location_K1_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_location_K1_btn_minus, &style_menu_screen_spinbox_location_K1_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_location_K2
	ui->menu_screen_spinbox_location_K2 = lv_spinbox_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_pos(ui->menu_screen_spinbox_location_K2, 165, 50);
	lv_obj_set_width(ui->menu_screen_spinbox_location_K2, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_location_K2, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_location_K2, 3, 0);
	lv_spinbox_set_range(ui->menu_screen_spinbox_location_K2, -999, 999);
	lv_coord_t menu_screen_spinbox_location_K2_h = lv_obj_get_height(ui->menu_screen_spinbox_location_K2);
	ui->menu_screen_spinbox_location_K2_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_location_K2_btn, menu_screen_spinbox_location_K2_h, menu_screen_spinbox_location_K2_h);
	lv_obj_align_to(ui->menu_screen_spinbox_location_K2_btn, ui->menu_screen_spinbox_location_K2, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_location_K2_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_location_K2_btn, lv_menu_screen_spinbox_location_K2_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_location_K2_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_location_K2_btn_minus, menu_screen_spinbox_location_K2_h, menu_screen_spinbox_location_K2_h);
	lv_obj_align_to(ui->menu_screen_spinbox_location_K2_btn_minus, ui->menu_screen_spinbox_location_K2, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_location_K2_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_location_K2_btn_minus, lv_menu_screen_spinbox_location_K2_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_location_K2, 165, 50);

	//Write style for menu_screen_spinbox_location_K2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_location_K2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_location_K2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_location_K2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_location_K2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_location_K2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_location_K2, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_location_K2, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_location_K2, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_location_K2, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_location_K2, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_location_K2, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_location_K2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_location_K2, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_location_K2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_location_K2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_location_K2, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_location_K2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_location_K2, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_location_K2, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_location_K2, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_location_K2, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_location_K2, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_location_K2, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_location_K2, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_location_K2_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_location_K2_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_location_K2_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_location_K2_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_location_K2_btn, &style_menu_screen_spinbox_location_K2_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_location_K2_btn_minus, &style_menu_screen_spinbox_location_K2_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_location_theta
	ui->menu_screen_spinbox_location_theta = lv_spinbox_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_pos(ui->menu_screen_spinbox_location_theta, 165, 100);
	lv_obj_set_width(ui->menu_screen_spinbox_location_theta, 90);
	lv_obj_set_height(ui->menu_screen_spinbox_location_theta, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_location_theta, 3, 0);
	lv_spinbox_set_range(ui->menu_screen_spinbox_location_theta, -999, 999);
	lv_coord_t menu_screen_spinbox_location_theta_h = lv_obj_get_height(ui->menu_screen_spinbox_location_theta);
	ui->menu_screen_spinbox_location_theta_btn = lv_btn_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_location_theta_btn, menu_screen_spinbox_location_theta_h, menu_screen_spinbox_location_theta_h);
	lv_obj_align_to(ui->menu_screen_spinbox_location_theta_btn, ui->menu_screen_spinbox_location_theta, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_location_theta_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_location_theta_btn, lv_menu_screen_spinbox_location_theta_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_location_theta_btn_minus = lv_btn_create(ui->menu_screen_tabview_move_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_location_theta_btn_minus, menu_screen_spinbox_location_theta_h, menu_screen_spinbox_location_theta_h);
	lv_obj_align_to(ui->menu_screen_spinbox_location_theta_btn_minus, ui->menu_screen_spinbox_location_theta, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_location_theta_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_location_theta_btn_minus, lv_menu_screen_spinbox_location_theta_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_location_theta, 165, 100);

	//Write style for menu_screen_spinbox_location_theta, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_location_theta, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_location_theta, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_location_theta, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_location_theta, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_location_theta, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_location_theta, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_location_theta, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_location_theta, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_location_theta, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_location_theta, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_location_theta, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_location_theta, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_location_theta, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_location_theta, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_location_theta, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_location_theta, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_location_theta, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_location_theta, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_location_theta, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_location_theta, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_location_theta, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_location_theta, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_location_theta, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_location_theta, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_location_theta_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_location_theta_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_location_theta_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_location_theta_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_location_theta_btn, &style_menu_screen_spinbox_location_theta_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_location_theta_btn_minus, &style_menu_screen_spinbox_location_theta_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_location_alpha_text
	ui->menu_screen_label_location_alpha_text = lv_label_create(ui->menu_screen_tabview_move_tab_3);
	lv_label_set_text(ui->menu_screen_label_location_alpha_text, "Alpha系数:");
	lv_label_set_long_mode(ui->menu_screen_label_location_alpha_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_location_alpha_text, 0, 0);
	lv_obj_set_size(ui->menu_screen_label_location_alpha_text, 100, 40);

	//Write style for menu_screen_label_location_alpha_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_location_alpha_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_location_alpha_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_location_alpha_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_location_alpha_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_location_alpha_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_location_alpha_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_location_alpha_text, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_location_alpha_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_location_alpha_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_location_alpha_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_location_alpha_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_location_alpha_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_location_alpha_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_location_alpha_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_location_beta_text
	ui->menu_screen_label_location_beta_text = lv_label_create(ui->menu_screen_tabview_move_tab_3);
	lv_label_set_text(ui->menu_screen_label_location_beta_text, "Beta系数:");
	lv_label_set_long_mode(ui->menu_screen_label_location_beta_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_location_beta_text, 0, 50);
	lv_obj_set_size(ui->menu_screen_label_location_beta_text, 100, 40);

	//Write style for menu_screen_label_location_beta_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_location_beta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_location_beta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_location_beta_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_location_beta_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_location_beta_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_location_beta_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_location_beta_text, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_location_beta_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_location_beta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_location_beta_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_location_beta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_location_beta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_location_beta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_location_beta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_location_theta_text
	ui->menu_screen_label_location_theta_text = lv_label_create(ui->menu_screen_tabview_move_tab_3);
	lv_label_set_text(ui->menu_screen_label_location_theta_text, "Theta:");
	lv_label_set_long_mode(ui->menu_screen_label_location_theta_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_location_theta_text, 0, 100);
	lv_obj_set_size(ui->menu_screen_label_location_theta_text, 70, 40);

	//Write style for menu_screen_label_location_theta_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_location_theta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_location_theta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_location_theta_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_location_theta_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_location_theta_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_location_theta_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_location_theta_text, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_location_theta_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_location_theta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_location_theta_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_location_theta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_location_theta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_location_theta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_location_theta_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_car_location_text
	ui->menu_screen_label_car_location_text = lv_label_create(ui->menu_screen_tabview_move_tab_3);
	lv_label_set_text(ui->menu_screen_label_car_location_text, "小车定位：");
	lv_label_set_long_mode(ui->menu_screen_label_car_location_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_car_location_text, 0, 150);
	lv_obj_set_size(ui->menu_screen_label_car_location_text, 200, 32);

	//Write style for menu_screen_label_car_location_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_car_location_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_car_location_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_car_location_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_car_location_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_car_location_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_car_location_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_car_location_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_car_location_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_car_location_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_car_location_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_car_location_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_car_location_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_car_location_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_car_location_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_car_location
	ui->menu_screen_label_car_location = lv_label_create(ui->menu_screen_tabview_move_tab_3);
	lv_label_set_text(ui->menu_screen_label_car_location, "X=0m,Y=0m");
	lv_label_set_long_mode(ui->menu_screen_label_car_location, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_car_location, 85, 150);
	lv_obj_set_size(ui->menu_screen_label_car_location, 300, 32);

	//Write style for menu_screen_label_car_location, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_car_location, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_car_location, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_car_location, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_car_location, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_car_location, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_car_location, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_car_location, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_car_location, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_car_location, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_car_location, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_car_location, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_car_location, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_car_location, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_car_location, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes 串口设置
	ui->menu_screen_tabview_menu_tab_2 = lv_tabview_add_tab(ui->menu_screen_tabview_menu,"串口设置");
	lv_obj_t * menu_screen_tabview_menu_tab_2_label = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(menu_screen_tabview_menu_tab_2_label, "");

	//Write codes menu_screen_ddlist_com2_band
	ui->menu_screen_ddlist_com2_band = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com2_band, "4800\n9600\n19200\n38400\n57600\n115200\n230400\n460800\n921600");
	lv_obj_set_pos(ui->menu_screen_ddlist_com2_band, 121, 36);
	lv_obj_set_size(ui->menu_screen_ddlist_com2_band, 130, 30);

	//Write style for menu_screen_ddlist_com2_band, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com2_band, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com2_band, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com2_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com2_band, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com2_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com2_band, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com2_band, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com2_band, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com2_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com2_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com2_band, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com2_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com2_band, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com2_band, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com2_band, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com2_band_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com2_band_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_band_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_band), &style_menu_screen_ddlist_com2_band_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com2_band_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com2_band_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com2_band_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com2_band_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com2_band_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com2_band_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com2_band_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com2_band_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com2_band_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com2_band_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com2_band_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com2_band_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_band_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_band_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_band_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_band), &style_menu_screen_ddlist_com2_band_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_band), &style_menu_screen_ddlist_com2_band_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com2_parity
	ui->menu_screen_ddlist_com2_parity = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com2_parity, "无校验\n奇校验\n偶校验");
	lv_obj_set_pos(ui->menu_screen_ddlist_com2_parity, 267, 36);
	lv_obj_set_size(ui->menu_screen_ddlist_com2_parity, 130, 30);

	//Write style for menu_screen_ddlist_com2_parity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com2_parity, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com2_parity, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com2_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com2_parity, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com2_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com2_parity, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com2_parity, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com2_parity, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com2_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com2_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com2_parity, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com2_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com2_parity, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com2_parity, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com2_parity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com2_parity_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com2_parity_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_parity), &style_menu_screen_ddlist_com2_parity_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com2_parity_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com2_parity_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com2_parity_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_parity_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_parity), &style_menu_screen_ddlist_com2_parity_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_parity), &style_menu_screen_ddlist_com2_parity_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com2_stopbits
	ui->menu_screen_ddlist_com2_stopbits = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com2_stopbits, "0.5位\n1位\n1.5位\n2位");
	lv_obj_set_pos(ui->menu_screen_ddlist_com2_stopbits, 414, 36);
	lv_obj_set_size(ui->menu_screen_ddlist_com2_stopbits, 130, 30);

	//Write style for menu_screen_ddlist_com2_stopbits, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com2_stopbits, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com2_stopbits, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com2_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com2_stopbits, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com2_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com2_stopbits, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com2_stopbits, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com2_stopbits, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com2_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com2_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com2_stopbits, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com2_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com2_stopbits, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com2_stopbits, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com2_stopbits, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_stopbits), &style_menu_screen_ddlist_com2_stopbits_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com2_stopbits_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com2_stopbits_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_stopbits), &style_menu_screen_ddlist_com2_stopbits_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com2_stopbits), &style_menu_screen_ddlist_com2_stopbits_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_com2_text
	ui->menu_screen_label_com2_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_com2_text, "COM2");
	lv_label_set_long_mode(ui->menu_screen_label_com2_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_com2_text, 0, 40);
	lv_obj_set_size(ui->menu_screen_label_com2_text, 100, 22);

	//Write style for menu_screen_label_com2_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_com2_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_com2_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_com2_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_com2_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_com2_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_com2_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_band_text
	ui->menu_screen_label_band_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_band_text, "波特率");
	lv_label_set_long_mode(ui->menu_screen_label_band_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_band_text, 136, 0);
	lv_obj_set_size(ui->menu_screen_label_band_text, 100, 32);

	//Write style for menu_screen_label_band_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_band_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_band_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_band_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_band_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_band_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_band_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_parity_text
	ui->menu_screen_label_parity_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_parity_text, "校验位");
	lv_label_set_long_mode(ui->menu_screen_label_parity_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_parity_text, 282, 0);
	lv_obj_set_size(ui->menu_screen_label_parity_text, 100, 32);

	//Write style for menu_screen_label_parity_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_parity_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_parity_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_parity_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_parity_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_parity_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_parity_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_stopbits_text
	ui->menu_screen_label_stopbits_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_stopbits_text, "停止位");
	lv_label_set_long_mode(ui->menu_screen_label_stopbits_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_stopbits_text, 429, 0);
	lv_obj_set_size(ui->menu_screen_label_stopbits_text, 100, 32);

	//Write style for menu_screen_label_stopbits_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_stopbits_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_stopbits_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_stopbits_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_stopbits_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_stopbits_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_stopbits_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_cmd_receive_text
	ui->menu_screen_label_cmd_receive_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_cmd_receive_text, "命令接收");
	lv_label_set_long_mode(ui->menu_screen_label_cmd_receive_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_cmd_receive_text, 557, 0);
	lv_obj_set_size(ui->menu_screen_label_cmd_receive_text, 100, 32);

	//Write style for menu_screen_label_cmd_receive_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_cmd_receive_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_cmd_receive_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_cmd_receive_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_cmd_receive_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_cmd_receive_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_cmd_receive_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_com_checker_text
	ui->menu_screen_label_com_checker_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_com_checker_text, "接收校验");
	lv_label_set_long_mode(ui->menu_screen_label_com_checker_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_com_checker_text, 661, 0);
	lv_obj_set_size(ui->menu_screen_label_com_checker_text, 100, 32);

	//Write style for menu_screen_label_com_checker_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_com_checker_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_com_checker_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_com_checker_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_com_checker_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_com_checker_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_com_checker_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com2_cmd_receive
	ui->menu_screen_sw_com2_cmd_receive = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com2_cmd_receive, 587, 41);
	lv_obj_set_size(ui->menu_screen_sw_com2_cmd_receive, 40, 20);

	//Write style for menu_screen_sw_com2_cmd_receive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com2_cmd_receive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com2_cmd_receive, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com2_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com2_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com2_cmd_receive, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com2_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com2_cmd_receive, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com2_cmd_receive, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com2_cmd_receive, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com2_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com2_cmd_receive, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com2_cmd_receive, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com2_cmd_receive, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com2_cmd_receive, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com2_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com2_cmd_receive, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com2_cmd_receive, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com2_checker
	ui->menu_screen_sw_com2_checker = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com2_checker, 691, 41);
	lv_obj_set_size(ui->menu_screen_sw_com2_checker, 40, 20);

	//Write style for menu_screen_sw_com2_checker, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com2_checker, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com2_checker, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com2_checker, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com2_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com2_checker, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com2_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com2_checker, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com2_checker, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com2_checker, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com2_checker, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com2_checker, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com2_checker, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com2_checker, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com2_checker, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com2_checker, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com2_checker, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com2_checker, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_com4_text
	ui->menu_screen_label_com4_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_com4_text, "COM4");
	lv_label_set_long_mode(ui->menu_screen_label_com4_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_com4_text, 0, 90);
	lv_obj_set_size(ui->menu_screen_label_com4_text, 100, 22);

	//Write style for menu_screen_label_com4_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_com4_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_com4_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_com4_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_com4_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_com4_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_com4_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com4_band
	ui->menu_screen_ddlist_com4_band = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com4_band, "4800\n9600\n19200\n38400\n57600\n115200\n230400\n460800\n921600");
	lv_obj_set_pos(ui->menu_screen_ddlist_com4_band, 121, 85);
	lv_obj_set_size(ui->menu_screen_ddlist_com4_band, 130, 30);

	//Write style for menu_screen_ddlist_com4_band, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com4_band, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com4_band, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com4_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com4_band, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com4_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com4_band, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com4_band, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com4_band, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com4_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com4_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com4_band, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com4_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com4_band, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com4_band, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com4_band, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com4_band_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com4_band_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_band_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_band), &style_menu_screen_ddlist_com4_band_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com4_band_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com4_band_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com4_band_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com4_band_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com4_band_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com4_band_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com4_band_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com4_band_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com4_band_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com4_band_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com4_band_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com4_band_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_band_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_band_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_band_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_band), &style_menu_screen_ddlist_com4_band_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_band), &style_menu_screen_ddlist_com4_band_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com4_parity
	ui->menu_screen_ddlist_com4_parity = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com4_parity, "无校验\n奇校验\n偶校验");
	lv_obj_set_pos(ui->menu_screen_ddlist_com4_parity, 267, 84);
	lv_obj_set_size(ui->menu_screen_ddlist_com4_parity, 130, 30);

	//Write style for menu_screen_ddlist_com4_parity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com4_parity, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com4_parity, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com4_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com4_parity, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com4_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com4_parity, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com4_parity, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com4_parity, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com4_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com4_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com4_parity, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com4_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com4_parity, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com4_parity, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com4_parity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com4_parity_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com4_parity_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_parity), &style_menu_screen_ddlist_com4_parity_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com4_parity_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com4_parity_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com4_parity_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_parity_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_parity), &style_menu_screen_ddlist_com4_parity_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_parity), &style_menu_screen_ddlist_com4_parity_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com4_stopbits
	ui->menu_screen_ddlist_com4_stopbits = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com4_stopbits, "0.5位\n1位\n1.5位\n2位");
	lv_obj_set_pos(ui->menu_screen_ddlist_com4_stopbits, 414, 86);
	lv_obj_set_size(ui->menu_screen_ddlist_com4_stopbits, 130, 30);

	//Write style for menu_screen_ddlist_com4_stopbits, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com4_stopbits, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com4_stopbits, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com4_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com4_stopbits, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com4_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com4_stopbits, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com4_stopbits, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com4_stopbits, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com4_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com4_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com4_stopbits, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com4_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com4_stopbits, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com4_stopbits, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com4_stopbits, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_stopbits), &style_menu_screen_ddlist_com4_stopbits_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com4_stopbits_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com4_stopbits_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_stopbits), &style_menu_screen_ddlist_com4_stopbits_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com4_stopbits), &style_menu_screen_ddlist_com4_stopbits_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com4_cmd_receive
	ui->menu_screen_sw_com4_cmd_receive = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com4_cmd_receive, 587, 91);
	lv_obj_set_size(ui->menu_screen_sw_com4_cmd_receive, 40, 20);

	//Write style for menu_screen_sw_com4_cmd_receive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com4_cmd_receive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com4_cmd_receive, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com4_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com4_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com4_cmd_receive, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com4_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com4_cmd_receive, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com4_cmd_receive, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com4_cmd_receive, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com4_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com4_cmd_receive, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com4_cmd_receive, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com4_cmd_receive, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com4_cmd_receive, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com4_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com4_cmd_receive, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com4_cmd_receive, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com4_checker
	ui->menu_screen_sw_com4_checker = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com4_checker, 691, 91);
	lv_obj_set_size(ui->menu_screen_sw_com4_checker, 40, 20);

	//Write style for menu_screen_sw_com4_checker, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com4_checker, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com4_checker, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com4_checker, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com4_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com4_checker, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com4_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com4_checker, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com4_checker, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com4_checker, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com4_checker, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com4_checker, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com4_checker, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com4_checker, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com4_checker, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com4_checker, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com4_checker, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com4_checker, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com6_checker
	ui->menu_screen_sw_com6_checker = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com6_checker, 691, 141);
	lv_obj_set_size(ui->menu_screen_sw_com6_checker, 40, 20);

	//Write style for menu_screen_sw_com6_checker, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com6_checker, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com6_checker, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com6_checker, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com6_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com6_checker, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com6_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com6_checker, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com6_checker, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com6_checker, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com6_checker, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com6_checker, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com6_checker, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com6_checker, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com6_checker, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com6_checker, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com6_checker, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com6_checker, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com6_cmd_receive
	ui->menu_screen_sw_com6_cmd_receive = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com6_cmd_receive, 587, 141);
	lv_obj_set_size(ui->menu_screen_sw_com6_cmd_receive, 40, 20);

	//Write style for menu_screen_sw_com6_cmd_receive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com6_cmd_receive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com6_cmd_receive, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com6_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com6_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com6_cmd_receive, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com6_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com6_cmd_receive, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com6_cmd_receive, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com6_cmd_receive, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com6_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com6_cmd_receive, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com6_cmd_receive, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com6_cmd_receive, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com6_cmd_receive, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com6_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com6_cmd_receive, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com6_cmd_receive, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com6_stopbits
	ui->menu_screen_ddlist_com6_stopbits = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com6_stopbits, "0.5位\n1位\n1.5位\n2位");
	lv_obj_set_pos(ui->menu_screen_ddlist_com6_stopbits, 414, 136);
	lv_obj_set_size(ui->menu_screen_ddlist_com6_stopbits, 130, 30);

	//Write style for menu_screen_ddlist_com6_stopbits, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com6_stopbits, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com6_stopbits, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com6_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com6_stopbits, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com6_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com6_stopbits, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com6_stopbits, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com6_stopbits, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com6_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com6_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com6_stopbits, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com6_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com6_stopbits, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com6_stopbits, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com6_stopbits, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_stopbits), &style_menu_screen_ddlist_com6_stopbits_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com6_stopbits_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com6_stopbits_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_stopbits), &style_menu_screen_ddlist_com6_stopbits_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_stopbits), &style_menu_screen_ddlist_com6_stopbits_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com6_parity
	ui->menu_screen_ddlist_com6_parity = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com6_parity, "无校验\n奇校验\n偶校验");
	lv_obj_set_pos(ui->menu_screen_ddlist_com6_parity, 267, 135);
	lv_obj_set_size(ui->menu_screen_ddlist_com6_parity, 130, 30);

	//Write style for menu_screen_ddlist_com6_parity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com6_parity, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com6_parity, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com6_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com6_parity, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com6_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com6_parity, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com6_parity, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com6_parity, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com6_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com6_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com6_parity, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com6_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com6_parity, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com6_parity, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com6_parity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com6_parity_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com6_parity_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_parity), &style_menu_screen_ddlist_com6_parity_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com6_parity_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com6_parity_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com6_parity_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_parity_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_parity), &style_menu_screen_ddlist_com6_parity_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_parity), &style_menu_screen_ddlist_com6_parity_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com6_band
	ui->menu_screen_ddlist_com6_band = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com6_band, "4800\n9600\n19200\n38400\n57600\n115200\n230400\n460800\n921600");
	lv_obj_set_pos(ui->menu_screen_ddlist_com6_band, 121, 136);
	lv_obj_set_size(ui->menu_screen_ddlist_com6_band, 130, 30);

	//Write style for menu_screen_ddlist_com6_band, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com6_band, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com6_band, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com6_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com6_band, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com6_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com6_band, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com6_band, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com6_band, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com6_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com6_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com6_band, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com6_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com6_band, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com6_band, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com6_band, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com6_band_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com6_band_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_band_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_band), &style_menu_screen_ddlist_com6_band_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com6_band_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com6_band_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com6_band_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com6_band_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com6_band_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com6_band_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com6_band_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com6_band_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com6_band_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com6_band_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com6_band_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com6_band_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_band_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_band_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_band_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_band), &style_menu_screen_ddlist_com6_band_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com6_band), &style_menu_screen_ddlist_com6_band_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_com6_text
	ui->menu_screen_label_com6_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_com6_text, "COM6");
	lv_label_set_long_mode(ui->menu_screen_label_com6_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_com6_text, 0, 140);
	lv_obj_set_size(ui->menu_screen_label_com6_text, 100, 22);

	//Write style for menu_screen_label_com6_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_com6_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_com6_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_com6_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_com6_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_com6_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_com6_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_com7_text
	ui->menu_screen_label_com7_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_com7_text, "COM7");
	lv_label_set_long_mode(ui->menu_screen_label_com7_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_com7_text, 0, 190);
	lv_obj_set_size(ui->menu_screen_label_com7_text, 100, 22);

	//Write style for menu_screen_label_com7_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_com7_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_com7_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_com7_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_com7_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_com7_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_com7_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com7_band
	ui->menu_screen_ddlist_com7_band = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com7_band, "4800\n9600\n19200\n38400\n57600\n115200\n230400\n460800\n921600");
	lv_obj_set_pos(ui->menu_screen_ddlist_com7_band, 121, 186);
	lv_obj_set_size(ui->menu_screen_ddlist_com7_band, 130, 30);

	//Write style for menu_screen_ddlist_com7_band, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com7_band, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com7_band, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com7_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com7_band, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com7_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com7_band, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com7_band, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com7_band, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com7_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com7_band, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com7_band, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com7_band, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com7_band, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com7_band, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com7_band, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com7_band_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com7_band_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_band_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_band), &style_menu_screen_ddlist_com7_band_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com7_band_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com7_band_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com7_band_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com7_band_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com7_band_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com7_band_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com7_band_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com7_band_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com7_band_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com7_band_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com7_band_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com7_band_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_band_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_band_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_band_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_band), &style_menu_screen_ddlist_com7_band_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_band), &style_menu_screen_ddlist_com7_band_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com7_parity
	ui->menu_screen_ddlist_com7_parity = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com7_parity, "无校验\n奇校验\n偶校验");
	lv_obj_set_pos(ui->menu_screen_ddlist_com7_parity, 267, 186);
	lv_obj_set_size(ui->menu_screen_ddlist_com7_parity, 130, 30);

	//Write style for menu_screen_ddlist_com7_parity, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com7_parity, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com7_parity, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com7_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com7_parity, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com7_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com7_parity, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com7_parity, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com7_parity, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com7_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com7_parity, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com7_parity, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com7_parity, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com7_parity, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com7_parity, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com7_parity, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com7_parity_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com7_parity_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_parity), &style_menu_screen_ddlist_com7_parity_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com7_parity_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com7_parity_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com7_parity_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_parity_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_parity), &style_menu_screen_ddlist_com7_parity_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_parity), &style_menu_screen_ddlist_com7_parity_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_ddlist_com7_stopbits
	ui->menu_screen_ddlist_com7_stopbits = lv_dropdown_create(ui->menu_screen_tabview_menu_tab_2);
	lv_dropdown_set_options(ui->menu_screen_ddlist_com7_stopbits, "0.5位\n1位\n1.5位\n2位");
	lv_obj_set_pos(ui->menu_screen_ddlist_com7_stopbits, 414, 186);
	lv_obj_set_size(ui->menu_screen_ddlist_com7_stopbits, 130, 30);

	//Write style for menu_screen_ddlist_com7_stopbits, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_ddlist_com7_stopbits, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_ddlist_com7_stopbits, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_ddlist_com7_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_ddlist_com7_stopbits, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_ddlist_com7_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_ddlist_com7_stopbits, lv_color_hex(0xe1e6ee), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_ddlist_com7_stopbits, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_ddlist_com7_stopbits, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_ddlist_com7_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_ddlist_com7_stopbits, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_ddlist_com7_stopbits, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_ddlist_com7_stopbits, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_ddlist_com7_stopbits, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_ddlist_com7_stopbits, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_ddlist_com7_stopbits, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_CHECKED for &style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked
	static lv_style_t style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked;
	ui_init_style(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked);
	
	lv_style_set_border_width(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, lv_color_hex(0x00a1b5));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_stopbits), &style_menu_screen_ddlist_com7_stopbits_extra_list_selected_checked, LV_PART_SELECTED|LV_STATE_CHECKED);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com7_stopbits_extra_list_main_default
	static lv_style_t style_menu_screen_ddlist_com7_stopbits_extra_list_main_default;
	ui_init_style(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default);
	
	lv_style_set_max_height(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, 90);
	lv_style_set_text_color(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, 255);
	lv_style_set_border_width(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_stopbits), &style_menu_screen_ddlist_com7_stopbits_extra_list_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default
	static lv_style_t style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default;
	ui_init_style(&style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default, lv_color_hex(0x00ff00));
	lv_style_set_bg_grad_dir(&style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(lv_dropdown_get_list(ui->menu_screen_ddlist_com7_stopbits), &style_menu_screen_ddlist_com7_stopbits_extra_list_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com7_cmd_receive
	ui->menu_screen_sw_com7_cmd_receive = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com7_cmd_receive, 587, 191);
	lv_obj_set_size(ui->menu_screen_sw_com7_cmd_receive, 40, 20);

	//Write style for menu_screen_sw_com7_cmd_receive, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com7_cmd_receive, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com7_cmd_receive, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com7_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com7_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com7_cmd_receive, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com7_cmd_receive, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com7_cmd_receive, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com7_cmd_receive, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com7_cmd_receive, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com7_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com7_cmd_receive, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com7_cmd_receive, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com7_cmd_receive, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com7_cmd_receive, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com7_cmd_receive, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com7_cmd_receive, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com7_cmd_receive, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_com7_checker
	ui->menu_screen_sw_com7_checker = lv_switch_create(ui->menu_screen_tabview_menu_tab_2);
	lv_obj_set_pos(ui->menu_screen_sw_com7_checker, 691, 191);
	lv_obj_set_size(ui->menu_screen_sw_com7_checker, 40, 20);

	//Write style for menu_screen_sw_com7_checker, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com7_checker, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com7_checker, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com7_checker, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com7_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com7_checker, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_com7_checker, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_com7_checker, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com7_checker, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com7_checker, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com7_checker, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com7_checker, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_com7_checker, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_com7_checker, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_com7_checker, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_com7_checker, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_com7_checker, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_com7_checker, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_com_text
	ui->menu_screen_label_com_text = lv_label_create(ui->menu_screen_tabview_menu_tab_2);
	lv_label_set_text(ui->menu_screen_label_com_text, "串口号");
	lv_label_set_long_mode(ui->menu_screen_label_com_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_com_text, 0, 0);
	lv_obj_set_size(ui->menu_screen_label_com_text, 100, 32);

	//Write style for menu_screen_label_com_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_com_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_com_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_com_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_com_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_com_text, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_com_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_line_vline1
	ui->menu_screen_line_vline1 = lv_line_create(ui->menu_screen_tabview_menu_tab_2);
	static lv_point_t menu_screen_line_vline1[] ={{0, 0},{0, 215},};
	lv_line_set_points(ui->menu_screen_line_vline1, menu_screen_line_vline1, 2);
	lv_obj_set_pos(ui->menu_screen_line_vline1, 557, 0);
	lv_obj_set_size(ui->menu_screen_line_vline1, 5, 215);

	//Write style for menu_screen_line_vline1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_line_width(ui->menu_screen_line_vline1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_color(ui->menu_screen_line_vline1, lv_color_hex(0x757575), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_opa(ui->menu_screen_line_vline1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_rounded(ui->menu_screen_line_vline1, true, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_line_vline2
	ui->menu_screen_line_vline2 = lv_line_create(ui->menu_screen_tabview_menu_tab_2);
	static lv_point_t menu_screen_line_vline2[] ={{0, 0},{0, 215},};
	lv_line_set_points(ui->menu_screen_line_vline2, menu_screen_line_vline2, 2);
	lv_obj_set_pos(ui->menu_screen_line_vline2, 104, 0);
	lv_obj_set_size(ui->menu_screen_line_vline2, 5, 215);

	//Write style for menu_screen_line_vline2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_line_width(ui->menu_screen_line_vline2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_color(ui->menu_screen_line_vline2, lv_color_hex(0x757575), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_opa(ui->menu_screen_line_vline2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_rounded(ui->menu_screen_line_vline2, true, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_line_hline
	ui->menu_screen_line_hline = lv_line_create(ui->menu_screen_tabview_menu_tab_2);
	static lv_point_t menu_screen_line_hline[] ={{0, 0},{750, 0},};
	lv_line_set_points(ui->menu_screen_line_hline, menu_screen_line_hline, 2);
	lv_obj_set_pos(ui->menu_screen_line_hline, 7, 27);
	lv_obj_set_size(ui->menu_screen_line_hline, 749, 1);

	//Write style for menu_screen_line_hline, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_line_width(ui->menu_screen_line_hline, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_color(ui->menu_screen_line_hline, lv_color_hex(0x757575), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_opa(ui->menu_screen_line_hline, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_line_rounded(ui->menu_screen_line_hline, true, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_btn_uart_application
	ui->menu_screen_btn_uart_application = lv_btn_create(ui->menu_screen_tabview_menu_tab_2);
	ui->menu_screen_btn_uart_application_label = lv_label_create(ui->menu_screen_btn_uart_application);
	lv_label_set_text(ui->menu_screen_btn_uart_application_label, "应用设置");
	lv_label_set_long_mode(ui->menu_screen_btn_uart_application_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->menu_screen_btn_uart_application_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->menu_screen_btn_uart_application, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->menu_screen_btn_uart_application_label, LV_PCT(100));
	lv_obj_set_pos(ui->menu_screen_btn_uart_application, 0, 240);
	lv_obj_set_size(ui->menu_screen_btn_uart_application, 100, 32);

	//Write style for menu_screen_btn_uart_application, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_btn_uart_application, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_btn_uart_application, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_btn_uart_application, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_btn_uart_application, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_btn_uart_application, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_btn_uart_application, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_btn_uart_application, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_btn_uart_application, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_btn_uart_application, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_btn_uart_application, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_btn_uart_save
	ui->menu_screen_btn_uart_save = lv_btn_create(ui->menu_screen_tabview_menu_tab_2);
	ui->menu_screen_btn_uart_save_label = lv_label_create(ui->menu_screen_btn_uart_save);
	lv_label_set_text(ui->menu_screen_btn_uart_save_label, "保存并应用");
	lv_label_set_long_mode(ui->menu_screen_btn_uart_save_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->menu_screen_btn_uart_save_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->menu_screen_btn_uart_save, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->menu_screen_btn_uart_save_label, LV_PCT(100));
	lv_obj_set_pos(ui->menu_screen_btn_uart_save, 120, 240);
	lv_obj_set_size(ui->menu_screen_btn_uart_save, 100, 32);

	//Write style for menu_screen_btn_uart_save, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_btn_uart_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_btn_uart_save, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_btn_uart_save, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_btn_uart_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_btn_uart_save, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_btn_uart_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_btn_uart_save, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_btn_uart_save, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_btn_uart_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_btn_uart_save, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes 其他设置
	ui->menu_screen_tabview_menu_tab_3 = lv_tabview_add_tab(ui->menu_screen_tabview_menu,"其他设置");
	lv_obj_t * menu_screen_tabview_menu_tab_3_label = lv_label_create(ui->menu_screen_tabview_menu_tab_3);
	lv_label_set_text(menu_screen_tabview_menu_tab_3_label, "");

	//Write codes menu_screen_label_beep_open_text
	ui->menu_screen_label_beep_open_text = lv_label_create(ui->menu_screen_tabview_menu_tab_3);
	lv_label_set_text(ui->menu_screen_label_beep_open_text, "蜂鸣器：");
	lv_label_set_long_mode(ui->menu_screen_label_beep_open_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_beep_open_text, 0, 0);
	lv_obj_set_size(ui->menu_screen_label_beep_open_text, 84, 22);

	//Write style for menu_screen_label_beep_open_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_beep_open_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_beep_open_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_beep_open_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_beep_open_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_beep_open_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_beep_open_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_beep_open
	ui->menu_screen_sw_beep_open = lv_switch_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_pos(ui->menu_screen_sw_beep_open, 100, 0);
	lv_obj_set_size(ui->menu_screen_sw_beep_open, 40, 20);

	//Write style for menu_screen_sw_beep_open, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_beep_open, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_beep_open, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_beep_open, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_beep_open, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_beep_open, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_beep_open, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_beep_open, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_beep_open, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_beep_open, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_beep_open, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_beep_open, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_beep_open, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_beep_open, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_beep_open, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_beep_open, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_beep_open, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_beep_open, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_low_power
	ui->menu_screen_sw_low_power = lv_switch_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_pos(ui->menu_screen_sw_low_power, 100, 40);
	lv_obj_set_size(ui->menu_screen_sw_low_power, 40, 20);

	//Write style for menu_screen_sw_low_power, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_low_power, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_low_power, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_low_power, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_low_power, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_low_power, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_low_power, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_low_power, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_low_power, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_low_power, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_low_power, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_low_power, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_low_power, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_low_power, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_low_power, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_low_power, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_low_power, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_low_power, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_low_power_text
	ui->menu_screen_label_low_power_text = lv_label_create(ui->menu_screen_tabview_menu_tab_3);
	lv_label_set_text(ui->menu_screen_label_low_power_text, "低压报警：");
	lv_label_set_long_mode(ui->menu_screen_label_low_power_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_low_power_text, 0, 40);
	lv_obj_set_size(ui->menu_screen_label_low_power_text, 106, 22);

	//Write style for menu_screen_label_low_power_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_low_power_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_low_power_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_low_power_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_low_power_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_low_power_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_low_power_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_nrf24l01_text
	ui->menu_screen_label_nrf24l01_text = lv_label_create(ui->menu_screen_tabview_menu_tab_3);
	lv_label_set_text(ui->menu_screen_label_nrf24l01_text, "使用NRF24L01无线模块：");
	lv_label_set_long_mode(ui->menu_screen_label_nrf24l01_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_nrf24l01_text, 200, 0);
	lv_obj_set_size(ui->menu_screen_label_nrf24l01_text, 227, 22);

	//Write style for menu_screen_label_nrf24l01_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_nrf24l01_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_nrf24l01_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_nrf24l01_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_nrf24l01_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_nrf24l01_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_nrf24l01_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_nrf24l01
	ui->menu_screen_sw_nrf24l01 = lv_switch_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_pos(ui->menu_screen_sw_nrf24l01, 430, 0);
	lv_obj_set_size(ui->menu_screen_sw_nrf24l01, 40, 20);

	//Write style for menu_screen_sw_nrf24l01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_nrf24l01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_nrf24l01, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_nrf24l01, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_nrf24l01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_nrf24l01, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_nrf24l01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_nrf24l01, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_nrf24l01, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_nrf24l01, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_nrf24l01, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_nrf24l01, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_nrf24l01, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_nrf24l01, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_nrf24l01, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_nrf24l01, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_nrf24l01, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_nrf24l01, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_esp8266_text
	ui->menu_screen_label_esp8266_text = lv_label_create(ui->menu_screen_tabview_menu_tab_3);
	lv_label_set_text(ui->menu_screen_label_esp8266_text, "使用ESP8266网络模块：");
	lv_label_set_long_mode(ui->menu_screen_label_esp8266_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_esp8266_text, 200, 40);
	lv_obj_set_size(ui->menu_screen_label_esp8266_text, 227, 22);

	//Write style for menu_screen_label_esp8266_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_esp8266_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_esp8266_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_esp8266_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_esp8266_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_esp8266_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_esp8266_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_esp8266
	ui->menu_screen_sw_esp8266 = lv_switch_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_pos(ui->menu_screen_sw_esp8266, 430, 40);
	lv_obj_set_size(ui->menu_screen_sw_esp8266, 40, 20);

	//Write style for menu_screen_sw_esp8266, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_esp8266, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_esp8266, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_esp8266, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_esp8266, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_esp8266, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_esp8266, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_esp8266, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_esp8266, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_esp8266, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_esp8266, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_esp8266, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_esp8266, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_esp8266, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_esp8266, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_esp8266, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_esp8266, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_esp8266, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_bluetooth_text
	ui->menu_screen_label_bluetooth_text = lv_label_create(ui->menu_screen_tabview_menu_tab_3);
	lv_label_set_text(ui->menu_screen_label_bluetooth_text, "使用HC-04蓝牙模块：");
	lv_label_set_long_mode(ui->menu_screen_label_bluetooth_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_bluetooth_text, 200, 80);
	lv_obj_set_size(ui->menu_screen_label_bluetooth_text, 227, 22);

	//Write style for menu_screen_label_bluetooth_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_bluetooth_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_bluetooth_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_bluetooth_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_bluetooth_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_bluetooth_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_bluetooth_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_sw_bluetooth
	ui->menu_screen_sw_bluetooth = lv_switch_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_pos(ui->menu_screen_sw_bluetooth, 430, 80);
	lv_obj_set_size(ui->menu_screen_sw_bluetooth, 40, 20);

	//Write style for menu_screen_sw_bluetooth, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_bluetooth, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_bluetooth, lv_color_hex(0xe6e2e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_bluetooth, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_bluetooth, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_bluetooth, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_sw_bluetooth, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_sw_bluetooth, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_bluetooth, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_bluetooth, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_bluetooth, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_CHECKED);
	lv_obj_set_style_border_width(ui->menu_screen_sw_bluetooth, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

	//Write style for menu_screen_sw_bluetooth, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_sw_bluetooth, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_sw_bluetooth, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_sw_bluetooth, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_sw_bluetooth, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_sw_bluetooth, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_low_power_value_text
	ui->menu_screen_label_low_power_value_text = lv_label_create(ui->menu_screen_tabview_menu_tab_3);
	lv_label_set_text(ui->menu_screen_label_low_power_value_text, "低压报警阈值：");
	lv_label_set_long_mode(ui->menu_screen_label_low_power_value_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_low_power_value_text, 0, 123);
	lv_obj_set_size(ui->menu_screen_label_low_power_value_text, 132, 22);

	//Write style for menu_screen_label_low_power_value_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_low_power_value_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_low_power_value_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_low_power_value_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_low_power_value_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_low_power_value_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_low_power_value_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_spinbox_low_power_value
	ui->menu_screen_spinbox_low_power_value = lv_spinbox_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_pos(ui->menu_screen_spinbox_low_power_value, 361, 111);
	lv_obj_set_width(ui->menu_screen_spinbox_low_power_value, 70);
	lv_obj_set_height(ui->menu_screen_spinbox_low_power_value, 40);
	lv_spinbox_set_digit_format(ui->menu_screen_spinbox_low_power_value, 4, 2);
	lv_spinbox_set_range(ui->menu_screen_spinbox_low_power_value, -9999, 9999);
	lv_coord_t menu_screen_spinbox_low_power_value_h = lv_obj_get_height(ui->menu_screen_spinbox_low_power_value);
	ui->menu_screen_spinbox_low_power_value_btn = lv_btn_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_low_power_value_btn, menu_screen_spinbox_low_power_value_h, menu_screen_spinbox_low_power_value_h);
	lv_obj_align_to(ui->menu_screen_spinbox_low_power_value_btn, ui->menu_screen_spinbox_low_power_value, LV_ALIGN_OUT_RIGHT_MID, 5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_low_power_value_btn, LV_SYMBOL_PLUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_low_power_value_btn, lv_menu_screen_spinbox_low_power_value_increment_event_cb, LV_EVENT_ALL, NULL);
	ui->menu_screen_spinbox_low_power_value_btn_minus = lv_btn_create(ui->menu_screen_tabview_menu_tab_3);
	lv_obj_set_size(ui->menu_screen_spinbox_low_power_value_btn_minus, menu_screen_spinbox_low_power_value_h, menu_screen_spinbox_low_power_value_h);
	lv_obj_align_to(ui->menu_screen_spinbox_low_power_value_btn_minus, ui->menu_screen_spinbox_low_power_value, LV_ALIGN_OUT_LEFT_MID, -5, 0);
	lv_obj_set_style_bg_img_src(ui->menu_screen_spinbox_low_power_value_btn_minus, LV_SYMBOL_MINUS, 0);
	lv_obj_add_event_cb(ui->menu_screen_spinbox_low_power_value_btn_minus, lv_menu_screen_spinbox_low_power_value_decrement_event_cb, LV_EVENT_ALL, NULL);
	lv_obj_set_pos(ui->menu_screen_spinbox_low_power_value, 361, 111);

	//Write style for menu_screen_spinbox_low_power_value, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_low_power_value, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_low_power_value, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_low_power_value, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_spinbox_low_power_value, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_spinbox_low_power_value, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_spinbox_low_power_value, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_spinbox_low_power_value, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_spinbox_low_power_value, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_spinbox_low_power_value, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_spinbox_low_power_value, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_spinbox_low_power_value, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_low_power_value, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_low_power_value, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_low_power_value, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_spinbox_low_power_value, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_spinbox_low_power_value, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_spinbox_low_power_value, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_spinbox_low_power_value, Part: LV_PART_CURSOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->menu_screen_spinbox_low_power_value, lv_color_hex(0xffffff), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_spinbox_low_power_value, &CH_Font_16, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_spinbox_low_power_value, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_spinbox_low_power_value, 255, LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_spinbox_low_power_value, lv_color_hex(0x2195f6), LV_PART_CURSOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_spinbox_low_power_value, LV_GRAD_DIR_NONE, LV_PART_CURSOR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_spinbox_low_power_value_extra_btns_main_default
	static lv_style_t style_menu_screen_spinbox_low_power_value_extra_btns_main_default;
	ui_init_style(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default);
	
	lv_style_set_text_color(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_text_font(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, &CH_Font_16);
	lv_style_set_text_opa(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, 255);
	lv_style_set_bg_opa(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, lv_color_hex(0x2195f6));
	lv_style_set_bg_grad_dir(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, 0);
	lv_style_set_radius(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, 5);
	lv_style_set_shadow_width(&style_menu_screen_spinbox_low_power_value_extra_btns_main_default, 0);
	lv_obj_add_style(ui->menu_screen_spinbox_low_power_value_btn, &style_menu_screen_spinbox_low_power_value_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_spinbox_low_power_value_btn_minus, &style_menu_screen_spinbox_low_power_value_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_btn_other_save
	ui->menu_screen_btn_other_save = lv_btn_create(ui->menu_screen_tabview_menu_tab_3);
	ui->menu_screen_btn_other_save_label = lv_label_create(ui->menu_screen_btn_other_save);
	lv_label_set_text(ui->menu_screen_btn_other_save_label, "保存并应用");
	lv_label_set_long_mode(ui->menu_screen_btn_other_save_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->menu_screen_btn_other_save_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->menu_screen_btn_other_save, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->menu_screen_btn_other_save_label, LV_PCT(100));
	lv_obj_set_pos(ui->menu_screen_btn_other_save, 0, 300);
	lv_obj_set_size(ui->menu_screen_btn_other_save, 100, 32);

	//Write style for menu_screen_btn_other_save, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_btn_other_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_btn_other_save, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_btn_other_save, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_btn_other_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_btn_other_save, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_btn_other_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_btn_other_save, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_btn_other_save, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_btn_other_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_btn_other_save, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_slider_low_power_value
	ui->menu_screen_slider_low_power_value = lv_slider_create(ui->menu_screen_tabview_menu_tab_3);
	lv_slider_set_range(ui->menu_screen_slider_low_power_value, 0, 16000);
	lv_slider_set_mode(ui->menu_screen_slider_low_power_value, LV_SLIDER_MODE_NORMAL);
	lv_slider_set_value(ui->menu_screen_slider_low_power_value, 12000, LV_ANIM_OFF);
	lv_obj_set_pos(ui->menu_screen_slider_low_power_value, 135, 126);
	lv_obj_set_size(ui->menu_screen_slider_low_power_value, 167, 8);

	//Write style for menu_screen_slider_low_power_value, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_slider_low_power_value, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_slider_low_power_value, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_slider_low_power_value, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_slider_low_power_value, 50, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_outline_width(ui->menu_screen_slider_low_power_value, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_slider_low_power_value, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for menu_screen_slider_low_power_value, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_slider_low_power_value, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_slider_low_power_value, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_slider_low_power_value, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_slider_low_power_value, 50, LV_PART_INDICATOR|LV_STATE_DEFAULT);

	//Write style for menu_screen_slider_low_power_value, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_slider_low_power_value, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_slider_low_power_value, lv_color_hex(0x2195f6), LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_slider_low_power_value, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_slider_low_power_value, 50, LV_PART_KNOB|LV_STATE_DEFAULT);

	//Write codes 程序信息
	ui->menu_screen_tabview_menu_tab_4 = lv_tabview_add_tab(ui->menu_screen_tabview_menu,"程序信息");
	lv_obj_t * menu_screen_tabview_menu_tab_4_label = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(menu_screen_tabview_menu_tab_4_label, "");

	//Write codes menu_screen_label_pcb_version
	ui->menu_screen_label_pcb_version = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_pcb_version, "V4.1.0");
	lv_label_set_long_mode(ui->menu_screen_label_pcb_version, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_pcb_version, 101, 128);
	lv_obj_set_size(ui->menu_screen_label_pcb_version, 96, 32);

	//Write style for menu_screen_label_pcb_version, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_pcb_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_pcb_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_pcb_version, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_pcb_version, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_pcb_version, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_pcb_version, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_pcb_version, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_pcb_version, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_pcb_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_pcb_version, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_pcb_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_pcb_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_pcb_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_pcb_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_pcb_version_text
	ui->menu_screen_label_pcb_version_text = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_pcb_version_text, "PCB版本：");
	lv_label_set_long_mode(ui->menu_screen_label_pcb_version_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_pcb_version_text, 1, 128);
	lv_obj_set_size(ui->menu_screen_label_pcb_version_text, 96, 32);

	//Write style for menu_screen_label_pcb_version_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_pcb_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_pcb_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_pcb_version_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_pcb_version_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_pcb_version_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_pcb_version_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_pcb_version_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_pcb_version_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_pcb_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_pcb_version_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_pcb_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_pcb_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_pcb_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_pcb_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_orgization
	ui->menu_screen_label_project_orgization = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_orgization, "组织XXX");
	lv_label_set_long_mode(ui->menu_screen_label_project_orgization, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_orgization, 100, 96);
	lv_obj_set_size(ui->menu_screen_label_project_orgization, 480, 32);

	//Write style for menu_screen_label_project_orgization, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_orgization, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_orgization, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_orgization, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_orgization, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_orgization, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_orgization, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_orgization, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_orgization, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_orgization, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_orgization, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_orgization, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_orgization, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_orgization, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_orgization, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_orgization_text
	ui->menu_screen_label_project_orgization_text = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_orgization_text, "项目组织：");
	lv_label_set_long_mode(ui->menu_screen_label_project_orgization_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_orgization_text, 0, 96);
	lv_obj_set_size(ui->menu_screen_label_project_orgization_text, 96, 32);

	//Write style for menu_screen_label_project_orgization_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_orgization_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_orgization_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_orgization_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_orgization_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_orgization_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_orgization_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_orgization_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_orgization_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_orgization_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_orgization_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_orgization_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_orgization_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_orgization_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_orgization_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_version
	ui->menu_screen_label_project_version = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_version, "V4.1.0");
	lv_label_set_long_mode(ui->menu_screen_label_project_version, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_version, 100, 64);
	lv_obj_set_size(ui->menu_screen_label_project_version, 96, 32);

	//Write style for menu_screen_label_project_version, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_version, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_version, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_version, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_version, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_version, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_version, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_version, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_version_text
	ui->menu_screen_label_project_version_text = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_version_text, "项目版本：");
	lv_label_set_long_mode(ui->menu_screen_label_project_version_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_version_text, 0, 64);
	lv_obj_set_size(ui->menu_screen_label_project_version_text, 96, 32);

	//Write style for menu_screen_label_project_version_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_version_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_version_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_version_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_version_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_version_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_version_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_version_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_version_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_name
	ui->menu_screen_label_project_name = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_name, "基于XXX的XXX");
	lv_label_set_long_mode(ui->menu_screen_label_project_name, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_name, 100, 32);
	lv_obj_set_size(ui->menu_screen_label_project_name, 480, 32);

	//Write style for menu_screen_label_project_name, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_name, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_name, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_name, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_name, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_name, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_name, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_name, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_name_text
	ui->menu_screen_label_project_name_text = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_name_text, "项目名称：");
	lv_label_set_long_mode(ui->menu_screen_label_project_name_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_name_text, 0, 32);
	lv_obj_set_size(ui->menu_screen_label_project_name_text, 96, 32);

	//Write style for menu_screen_label_project_name_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_name_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_name_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_name_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_name_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_name_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_name_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_name_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_name_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_name_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_name_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_name_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_name_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_name_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_name_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_another
	ui->menu_screen_label_project_another = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_another, "作者1，作者2");
	lv_label_set_long_mode(ui->menu_screen_label_project_another, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_another, 100, 0);
	lv_obj_set_size(ui->menu_screen_label_project_another, 480, 32);

	//Write style for menu_screen_label_project_another, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_another, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_another, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_another, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_another, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_another, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_another, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_another, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_another, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_another, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_another, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_another, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_another, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_another, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_another, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_label_project_another_text
	ui->menu_screen_label_project_another_text = lv_label_create(ui->menu_screen_tabview_menu_tab_4);
	lv_label_set_text(ui->menu_screen_label_project_another_text, "项目作者：");
	lv_label_set_long_mode(ui->menu_screen_label_project_another_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->menu_screen_label_project_another_text, 0, 0);
	lv_obj_set_size(ui->menu_screen_label_project_another_text, 96, 32);

	//Write style for menu_screen_label_project_another_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_label_project_another_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_label_project_another_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_label_project_another_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_label_project_another_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_label_project_another_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->menu_screen_label_project_another_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->menu_screen_label_project_another_text, 16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_label_project_another_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_label_project_another_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_label_project_another_text, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_label_project_another_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_label_project_another_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_label_project_another_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_label_project_another_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_btn_param_ret_main
	ui->menu_screen_btn_param_ret_main = lv_btn_create(ui->menu_screen);
	ui->menu_screen_btn_param_ret_main_label = lv_label_create(ui->menu_screen_btn_param_ret_main);
	lv_label_set_text(ui->menu_screen_btn_param_ret_main_label, "返回主页面");
	lv_label_set_long_mode(ui->menu_screen_btn_param_ret_main_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->menu_screen_btn_param_ret_main_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->menu_screen_btn_param_ret_main, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->menu_screen_btn_param_ret_main_label, LV_PCT(100));
	lv_obj_set_pos(ui->menu_screen_btn_param_ret_main, 20, 16);
	lv_obj_set_size(ui->menu_screen_btn_param_ret_main, 100, 32);

	//Write style for menu_screen_btn_param_ret_main, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_btn_param_ret_main, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_btn_param_ret_main, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_btn_param_ret_main, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_btn_param_ret_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_btn_param_ret_main, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_btn_param_ret_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_btn_param_ret_main, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_btn_param_ret_main, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_btn_param_ret_main, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_btn_param_ret_main, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_btn_ret_old_ui
	ui->menu_screen_btn_ret_old_ui = lv_btn_create(ui->menu_screen);
	ui->menu_screen_btn_ret_old_ui_label = lv_label_create(ui->menu_screen_btn_ret_old_ui);
	lv_label_set_text(ui->menu_screen_btn_ret_old_ui_label, "回到旧版UI界面");
	lv_label_set_long_mode(ui->menu_screen_btn_ret_old_ui_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->menu_screen_btn_ret_old_ui_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->menu_screen_btn_ret_old_ui, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->menu_screen_btn_ret_old_ui_label, LV_PCT(100));
	lv_obj_set_pos(ui->menu_screen_btn_ret_old_ui, 150, 16);
	lv_obj_set_size(ui->menu_screen_btn_ret_old_ui, 150, 32);

	//Write style for menu_screen_btn_ret_old_ui, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_btn_ret_old_ui, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_btn_ret_old_ui, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_btn_ret_old_ui, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_btn_ret_old_ui, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_btn_ret_old_ui, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_btn_ret_old_ui, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_btn_ret_old_ui, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_btn_ret_old_ui, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_btn_ret_old_ui, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_btn_ret_old_ui, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_btn_system_reset
	ui->menu_screen_btn_system_reset = lv_btn_create(ui->menu_screen);
	ui->menu_screen_btn_system_reset_label = lv_label_create(ui->menu_screen_btn_system_reset);
	lv_label_set_text(ui->menu_screen_btn_system_reset_label, "系统重启");
	lv_label_set_long_mode(ui->menu_screen_btn_system_reset_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->menu_screen_btn_system_reset_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->menu_screen_btn_system_reset, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->menu_screen_btn_system_reset_label, LV_PCT(100));
	lv_obj_set_pos(ui->menu_screen_btn_system_reset, 340, 16);
	lv_obj_set_size(ui->menu_screen_btn_system_reset, 100, 32);

	//Write style for menu_screen_btn_system_reset, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen_btn_system_reset, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_btn_system_reset, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_btn_system_reset, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->menu_screen_btn_system_reset, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_btn_system_reset, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_btn_system_reset, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->menu_screen_btn_system_reset, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->menu_screen_btn_system_reset, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->menu_screen_btn_system_reset, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->menu_screen_btn_system_reset, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Update current screen layout.
	lv_obj_update_layout(ui->menu_screen);

	//Init events for screen.
	events_init_menu_screen(ui);
}
