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

void setup_scr_lua_list_screen(lv_ui *ui)
{
	//Write codes lua_list_screen
	ui->lua_list_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->lua_list_screen, 800, 480);
	lv_obj_set_scrollbar_mode(ui->lua_list_screen, LV_SCROLLBAR_MODE_OFF);

	//Write style for lua_list_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_list_screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_list_lua_list
	ui->lua_list_screen_list_lua_list = lv_list_create(ui->lua_list_screen);
	ui->lua_list_screen_list_lua_list_item0 = lv_list_add_btn(ui->lua_list_screen_list_lua_list, LV_SYMBOL_FILE, "file1");
	lv_obj_set_pos(ui->lua_list_screen_list_lua_list, 20, 60);
	lv_obj_set_size(ui->lua_list_screen_list_lua_list, 300, 400);
	lv_obj_set_scrollbar_mode(ui->lua_list_screen_list_lua_list, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for &style_lua_list_screen_list_lua_list_main_main_default
	static lv_style_t style_lua_list_screen_list_lua_list_main_main_default;
	ui_init_style(&style_lua_list_screen_list_lua_list_main_main_default);
	
	lv_style_set_bg_opa(&style_lua_list_screen_list_lua_list_main_main_default, 255);
	lv_style_set_bg_color(&style_lua_list_screen_list_lua_list_main_main_default, lv_color_hex(0xEEEEEE));
	lv_style_set_bg_grad_dir(&style_lua_list_screen_list_lua_list_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_lua_list_screen_list_lua_list_main_main_default, 1);
	lv_style_set_border_opa(&style_lua_list_screen_list_lua_list_main_main_default, 255);
	lv_style_set_border_color(&style_lua_list_screen_list_lua_list_main_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_lua_list_screen_list_lua_list_main_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_lua_list_screen_list_lua_list_main_main_default, 3);
	lv_style_set_shadow_width(&style_lua_list_screen_list_lua_list_main_main_default, 0);
	lv_style_set_pad_top(&style_lua_list_screen_list_lua_list_main_main_default, 5);
	lv_style_set_pad_left(&style_lua_list_screen_list_lua_list_main_main_default, 5);
	lv_style_set_pad_right(&style_lua_list_screen_list_lua_list_main_main_default, 5);
	lv_style_set_pad_bottom(&style_lua_list_screen_list_lua_list_main_main_default, 5);
	lv_obj_add_style(ui->lua_list_screen_list_lua_list, &style_lua_list_screen_list_lua_list_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_lua_list_screen_list_lua_list_main_scrollbar_default
	static lv_style_t style_lua_list_screen_list_lua_list_main_scrollbar_default;
	ui_init_style(&style_lua_list_screen_list_lua_list_main_scrollbar_default);
	
	lv_style_set_bg_opa(&style_lua_list_screen_list_lua_list_main_scrollbar_default, 255);
	lv_style_set_bg_color(&style_lua_list_screen_list_lua_list_main_scrollbar_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_lua_list_screen_list_lua_list_main_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_style_set_radius(&style_lua_list_screen_list_lua_list_main_scrollbar_default, 3);
	lv_obj_add_style(ui->lua_list_screen_list_lua_list, &style_lua_list_screen_list_lua_list_main_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_lua_list_screen_list_lua_list_extra_btns_main_default
	static lv_style_t style_lua_list_screen_list_lua_list_extra_btns_main_default;
	ui_init_style(&style_lua_list_screen_list_lua_list_extra_btns_main_default);
	
	lv_style_set_bg_opa(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_lua_list_screen_list_lua_list_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_lua_list_screen_list_lua_list_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 0);
	lv_style_set_radius(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 3);
	lv_style_set_text_color(&style_lua_list_screen_list_lua_list_extra_btns_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_lua_list_screen_list_lua_list_extra_btns_main_default, &CH_Font_12);
	lv_style_set_text_opa(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 255);
	lv_style_set_pad_top(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 5);
	lv_style_set_pad_left(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 5);
	lv_style_set_pad_right(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 5);
	lv_style_set_pad_bottom(&style_lua_list_screen_list_lua_list_extra_btns_main_default, 5);
	lv_obj_add_style(ui->lua_list_screen_list_lua_list_item0, &style_lua_list_screen_list_lua_list_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_lua_list_screen_list_lua_list_extra_texts_main_default
	static lv_style_t style_lua_list_screen_list_lua_list_extra_texts_main_default;
	ui_init_style(&style_lua_list_screen_list_lua_list_extra_texts_main_default);
	
	lv_style_set_pad_top(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 5);
	lv_style_set_pad_left(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 5);
	lv_style_set_pad_right(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 5);
	lv_style_set_pad_bottom(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 5);
	lv_style_set_border_width(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 0);
	lv_style_set_text_color(&style_lua_list_screen_list_lua_list_extra_texts_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_lua_list_screen_list_lua_list_extra_texts_main_default, &CH_Font_12);
	lv_style_set_text_opa(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 255);
	lv_style_set_radius(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 3);
	lv_style_set_transform_width(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 0);
	lv_style_set_bg_opa(&style_lua_list_screen_list_lua_list_extra_texts_main_default, 255);
	lv_style_set_bg_color(&style_lua_list_screen_list_lua_list_extra_texts_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_lua_list_screen_list_lua_list_extra_texts_main_default, LV_GRAD_DIR_NONE);

	//Write codes lua_list_screen_ta_lua_content
	ui->lua_list_screen_ta_lua_content = lv_textarea_create(ui->lua_list_screen);
	lv_textarea_set_text(ui->lua_list_screen_ta_lua_content, "Hello World");
	lv_textarea_set_placeholder_text(ui->lua_list_screen_ta_lua_content, "");
	lv_textarea_set_password_bullet(ui->lua_list_screen_ta_lua_content, "*");
	lv_textarea_set_password_mode(ui->lua_list_screen_ta_lua_content, false);
	lv_textarea_set_one_line(ui->lua_list_screen_ta_lua_content, false);
	lv_textarea_set_accepted_chars(ui->lua_list_screen_ta_lua_content, "");
	lv_textarea_set_max_length(ui->lua_list_screen_ta_lua_content, 32);
	lv_obj_set_pos(ui->lua_list_screen_ta_lua_content, 340, 60);
	lv_obj_set_size(ui->lua_list_screen_ta_lua_content, 420, 320);

	//Write style for lua_list_screen_ta_lua_content, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_list_screen_ta_lua_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen_ta_lua_content, lv_color_hex(0xEEEEEE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen_ta_lua_content, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->lua_list_screen_ta_lua_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->lua_list_screen_ta_lua_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->lua_list_screen_ta_lua_content, lv_color_hex(0xe6e6e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->lua_list_screen_ta_lua_content, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_ta_lua_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_ta_lua_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_ta_lua_content, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_ta_lua_content, &CH_Font_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_ta_lua_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_list_screen_ta_lua_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_ta_lua_content, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_list_screen_ta_lua_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_list_screen_ta_lua_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_list_screen_ta_lua_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for lua_list_screen_ta_lua_content, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_list_screen_ta_lua_content, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen_ta_lua_content, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen_ta_lua_content, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_ta_lua_content, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_label_file_list_text
	ui->lua_list_screen_label_file_list_text = lv_label_create(ui->lua_list_screen);
	lv_label_set_text(ui->lua_list_screen_label_file_list_text, "文件列表：");
	lv_label_set_long_mode(ui->lua_list_screen_label_file_list_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_list_screen_label_file_list_text, 20, 40);
	lv_obj_set_size(ui->lua_list_screen_label_file_list_text, 100, 20);

	//Write style for lua_list_screen_label_file_list_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->lua_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_label_file_list_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_label_file_list_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_label_file_list_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_list_screen_label_file_list_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_list_screen_label_file_list_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_label_file_list_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_list_screen_label_file_list_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_label_lua_content_text
	ui->lua_list_screen_label_lua_content_text = lv_label_create(ui->lua_list_screen);
	lv_label_set_text(ui->lua_list_screen_label_lua_content_text, "文件内容：");
	lv_label_set_long_mode(ui->lua_list_screen_label_lua_content_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_list_screen_label_lua_content_text, 340, 40);
	lv_obj_set_size(ui->lua_list_screen_label_lua_content_text, 100, 20);

	//Write style for lua_list_screen_label_lua_content_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_list_screen_label_lua_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->lua_list_screen_label_lua_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_label_lua_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_label_lua_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_label_lua_content_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_label_lua_content_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_label_lua_content_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_list_screen_label_lua_content_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_list_screen_label_lua_content_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_label_lua_content_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_list_screen_label_lua_content_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_list_screen_label_lua_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_list_screen_label_lua_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_list_screen_label_lua_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_label_lua_operator_text
	ui->lua_list_screen_label_lua_operator_text = lv_label_create(ui->lua_list_screen);
	lv_label_set_text(ui->lua_list_screen_label_lua_operator_text, "文件操作：");
	lv_label_set_long_mode(ui->lua_list_screen_label_lua_operator_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_list_screen_label_lua_operator_text, 347, 395);
	lv_obj_set_size(ui->lua_list_screen_label_lua_operator_text, 100, 20);

	//Write style for lua_list_screen_label_lua_operator_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_label_lua_operator_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_label_lua_operator_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_label_lua_operator_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_list_screen_label_lua_operator_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_label_lua_operator_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_list_screen_label_lua_operator_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_list_screen_label_lua_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_btn_create_lua
	ui->lua_list_screen_btn_create_lua = lv_btn_create(ui->lua_list_screen);
	ui->lua_list_screen_btn_create_lua_label = lv_label_create(ui->lua_list_screen_btn_create_lua);
	lv_label_set_text(ui->lua_list_screen_btn_create_lua_label, "新建文件");
	lv_label_set_long_mode(ui->lua_list_screen_btn_create_lua_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->lua_list_screen_btn_create_lua_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->lua_list_screen_btn_create_lua, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->lua_list_screen_btn_create_lua_label, LV_PCT(100));
	lv_obj_set_pos(ui->lua_list_screen_btn_create_lua, 352, 426);
	lv_obj_set_size(ui->lua_list_screen_btn_create_lua, 80, 30);

	//Write style for lua_list_screen_btn_create_lua, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_list_screen_btn_create_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_btn_create_lua, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_btn_create_lua, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_btn_create_lua, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_btn_create_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_btn_create_lua, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_list_screen_btn_create_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen_btn_create_lua, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen_btn_create_lua, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_btn_create_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_btn_delete_lua
	ui->lua_list_screen_btn_delete_lua = lv_btn_create(ui->lua_list_screen);
	ui->lua_list_screen_btn_delete_lua_label = lv_label_create(ui->lua_list_screen_btn_delete_lua);
	lv_label_set_text(ui->lua_list_screen_btn_delete_lua_label, "删除文件");
	lv_label_set_long_mode(ui->lua_list_screen_btn_delete_lua_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->lua_list_screen_btn_delete_lua_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->lua_list_screen_btn_delete_lua, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->lua_list_screen_btn_delete_lua_label, LV_PCT(100));
	lv_obj_set_pos(ui->lua_list_screen_btn_delete_lua, 465, 426);
	lv_obj_set_size(ui->lua_list_screen_btn_delete_lua, 80, 30);

	//Write style for lua_list_screen_btn_delete_lua, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_list_screen_btn_delete_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_btn_delete_lua, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_btn_delete_lua, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_btn_delete_lua, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_btn_delete_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_btn_delete_lua, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_list_screen_btn_delete_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen_btn_delete_lua, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen_btn_delete_lua, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_btn_delete_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_btn_edit_lua
	ui->lua_list_screen_btn_edit_lua = lv_btn_create(ui->lua_list_screen);
	ui->lua_list_screen_btn_edit_lua_label = lv_label_create(ui->lua_list_screen_btn_edit_lua);
	lv_label_set_text(ui->lua_list_screen_btn_edit_lua_label, "修改文件");
	lv_label_set_long_mode(ui->lua_list_screen_btn_edit_lua_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->lua_list_screen_btn_edit_lua_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->lua_list_screen_btn_edit_lua, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->lua_list_screen_btn_edit_lua_label, LV_PCT(100));
	lv_obj_set_pos(ui->lua_list_screen_btn_edit_lua, 578, 426);
	lv_obj_set_size(ui->lua_list_screen_btn_edit_lua, 80, 30);

	//Write style for lua_list_screen_btn_edit_lua, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_list_screen_btn_edit_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_btn_edit_lua, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_btn_edit_lua, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_btn_edit_lua, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_btn_edit_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_btn_edit_lua, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_list_screen_btn_edit_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen_btn_edit_lua, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen_btn_edit_lua, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_btn_edit_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_btn_run_lua
	ui->lua_list_screen_btn_run_lua = lv_btn_create(ui->lua_list_screen);
	ui->lua_list_screen_btn_run_lua_label = lv_label_create(ui->lua_list_screen_btn_run_lua);
	lv_label_set_text(ui->lua_list_screen_btn_run_lua_label, "运行文件");
	lv_label_set_long_mode(ui->lua_list_screen_btn_run_lua_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->lua_list_screen_btn_run_lua_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->lua_list_screen_btn_run_lua, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->lua_list_screen_btn_run_lua_label, LV_PCT(100));
	lv_obj_set_pos(ui->lua_list_screen_btn_run_lua, 691, 426);
	lv_obj_set_size(ui->lua_list_screen_btn_run_lua, 80, 30);

	//Write style for lua_list_screen_btn_run_lua, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_list_screen_btn_run_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_btn_run_lua, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_btn_run_lua, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_btn_run_lua, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_btn_run_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_btn_run_lua, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_list_screen_btn_run_lua, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen_btn_run_lua, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen_btn_run_lua, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_btn_run_lua, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_btn_ret_prev
	ui->lua_list_screen_btn_ret_prev = lv_btn_create(ui->lua_list_screen);
	ui->lua_list_screen_btn_ret_prev_label = lv_label_create(ui->lua_list_screen_btn_ret_prev);
	lv_label_set_text(ui->lua_list_screen_btn_ret_prev_label, "返回上一级");
	lv_label_set_long_mode(ui->lua_list_screen_btn_ret_prev_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->lua_list_screen_btn_ret_prev_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->lua_list_screen_btn_ret_prev, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->lua_list_screen_btn_ret_prev_label, LV_PCT(100));
	lv_obj_set_pos(ui->lua_list_screen_btn_ret_prev, 20, 5);
	lv_obj_set_size(ui->lua_list_screen_btn_ret_prev, 100, 30);

	//Write style for lua_list_screen_btn_ret_prev, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_list_screen_btn_ret_prev, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_btn_ret_prev, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_btn_ret_prev, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_btn_ret_prev, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_btn_ret_prev, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_btn_ret_prev, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_list_screen_btn_ret_prev, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_list_screen_btn_ret_prev, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_list_screen_btn_ret_prev, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_btn_ret_prev, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_label_auto_load
	ui->lua_list_screen_label_auto_load = lv_label_create(ui->lua_list_screen);
	lv_label_set_text(ui->lua_list_screen_label_auto_load, "0:/");
	lv_label_set_long_mode(ui->lua_list_screen_label_auto_load, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_list_screen_label_auto_load, 230, 10);
	lv_obj_set_size(ui->lua_list_screen_label_auto_load, 500, 20);

	//Write style for lua_list_screen_label_auto_load, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_list_screen_label_auto_load, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_label_auto_load, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_label_auto_load, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_label_auto_load, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_label_auto_load, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_list_screen_label_auto_load, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_list_screen_label_auto_load, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_label_auto_load, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_list_screen_label_auto_load, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_list_screen_label_auto_load, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_list_screen_label_auto_load, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_list_screen_label_auto_load, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_list_screen_label_auto_load, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_label_auto_load, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_list_screen_label_auto_load_text
	ui->lua_list_screen_label_auto_load_text = lv_label_create(ui->lua_list_screen);
	lv_label_set_text(ui->lua_list_screen_label_auto_load_text, "自启动：");
	lv_label_set_long_mode(ui->lua_list_screen_label_auto_load_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_list_screen_label_auto_load_text, 157, 10);
	lv_obj_set_size(ui->lua_list_screen_label_auto_load_text, 73, 20);

	//Write style for lua_list_screen_label_auto_load_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_list_screen_label_auto_load_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_list_screen_label_auto_load_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_list_screen_label_auto_load_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_list_screen_label_auto_load_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_list_screen_label_auto_load_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_list_screen_label_auto_load_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_list_screen_label_auto_load_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_list_screen_label_auto_load_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_list_screen_label_auto_load_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_list_screen_label_auto_load_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_list_screen_label_auto_load_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_list_screen_label_auto_load_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_list_screen_label_auto_load_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_list_screen_label_auto_load_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//The custom code of lua_list_screen.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->lua_list_screen);

	//Init events for screen.
	events_init_lua_list_screen(ui);
}
