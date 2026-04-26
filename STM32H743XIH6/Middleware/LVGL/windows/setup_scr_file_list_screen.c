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

void setup_scr_file_list_screen(lv_ui *ui)
{
	//Write codes file_list_screen
	ui->file_list_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->file_list_screen, 800, 480);
	lv_obj_set_scrollbar_mode(ui->file_list_screen, LV_SCROLLBAR_MODE_OFF);

	//Write style for file_list_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->file_list_screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->file_list_screen, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->file_list_screen, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_list_file_list
	ui->file_list_screen_list_file_list = lv_list_create(ui->file_list_screen);
	ui->file_list_screen_list_file_list_item0 = lv_list_add_btn(ui->file_list_screen_list_file_list, LV_SYMBOL_DIRECTORY, "dir1");
	ui->file_list_screen_list_file_list_item1 = lv_list_add_btn(ui->file_list_screen_list_file_list, LV_SYMBOL_FILE, "file1");
	lv_obj_set_pos(ui->file_list_screen_list_file_list, 20, 60);
	lv_obj_set_size(ui->file_list_screen_list_file_list, 300, 400);
	lv_obj_set_scrollbar_mode(ui->file_list_screen_list_file_list, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for &style_file_list_screen_list_file_list_main_main_default
	static lv_style_t style_file_list_screen_list_file_list_main_main_default;
	ui_init_style(&style_file_list_screen_list_file_list_main_main_default);
	
	lv_style_set_pad_top(&style_file_list_screen_list_file_list_main_main_default, 5);
	lv_style_set_pad_left(&style_file_list_screen_list_file_list_main_main_default, 5);
	lv_style_set_pad_right(&style_file_list_screen_list_file_list_main_main_default, 5);
	lv_style_set_pad_bottom(&style_file_list_screen_list_file_list_main_main_default, 5);
	lv_style_set_bg_opa(&style_file_list_screen_list_file_list_main_main_default, 255);
	lv_style_set_bg_color(&style_file_list_screen_list_file_list_main_main_default, lv_color_hex(0xEEEEEE));
	lv_style_set_bg_grad_dir(&style_file_list_screen_list_file_list_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_file_list_screen_list_file_list_main_main_default, 1);
	lv_style_set_border_opa(&style_file_list_screen_list_file_list_main_main_default, 255);
	lv_style_set_border_color(&style_file_list_screen_list_file_list_main_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_file_list_screen_list_file_list_main_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_file_list_screen_list_file_list_main_main_default, 3);
	lv_style_set_shadow_width(&style_file_list_screen_list_file_list_main_main_default, 0);
	lv_obj_add_style(ui->file_list_screen_list_file_list, &style_file_list_screen_list_file_list_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_file_list_screen_list_file_list_main_scrollbar_default
	static lv_style_t style_file_list_screen_list_file_list_main_scrollbar_default;
	ui_init_style(&style_file_list_screen_list_file_list_main_scrollbar_default);
	
	lv_style_set_radius(&style_file_list_screen_list_file_list_main_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_file_list_screen_list_file_list_main_scrollbar_default, 255);
	lv_style_set_bg_color(&style_file_list_screen_list_file_list_main_scrollbar_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_file_list_screen_list_file_list_main_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(ui->file_list_screen_list_file_list, &style_file_list_screen_list_file_list_main_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_file_list_screen_list_file_list_extra_btns_main_default
	static lv_style_t style_file_list_screen_list_file_list_extra_btns_main_default;
	ui_init_style(&style_file_list_screen_list_file_list_extra_btns_main_default);
	
	lv_style_set_pad_top(&style_file_list_screen_list_file_list_extra_btns_main_default, 5);
	lv_style_set_pad_left(&style_file_list_screen_list_file_list_extra_btns_main_default, 5);
	lv_style_set_pad_right(&style_file_list_screen_list_file_list_extra_btns_main_default, 5);
	lv_style_set_pad_bottom(&style_file_list_screen_list_file_list_extra_btns_main_default, 5);
	lv_style_set_border_width(&style_file_list_screen_list_file_list_extra_btns_main_default, 0);
	lv_style_set_text_color(&style_file_list_screen_list_file_list_extra_btns_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_file_list_screen_list_file_list_extra_btns_main_default, &CH_Font_12);
	lv_style_set_text_opa(&style_file_list_screen_list_file_list_extra_btns_main_default, 255);
	lv_style_set_radius(&style_file_list_screen_list_file_list_extra_btns_main_default, 3);
	lv_style_set_bg_opa(&style_file_list_screen_list_file_list_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_file_list_screen_list_file_list_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_file_list_screen_list_file_list_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(ui->file_list_screen_list_file_list_item1, &style_file_list_screen_list_file_list_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->file_list_screen_list_file_list_item0, &style_file_list_screen_list_file_list_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_file_list_screen_list_file_list_extra_texts_main_default
	static lv_style_t style_file_list_screen_list_file_list_extra_texts_main_default;
	ui_init_style(&style_file_list_screen_list_file_list_extra_texts_main_default);
	
	lv_style_set_pad_top(&style_file_list_screen_list_file_list_extra_texts_main_default, 5);
	lv_style_set_pad_left(&style_file_list_screen_list_file_list_extra_texts_main_default, 5);
	lv_style_set_pad_right(&style_file_list_screen_list_file_list_extra_texts_main_default, 5);
	lv_style_set_pad_bottom(&style_file_list_screen_list_file_list_extra_texts_main_default, 5);
	lv_style_set_border_width(&style_file_list_screen_list_file_list_extra_texts_main_default, 0);
	lv_style_set_text_color(&style_file_list_screen_list_file_list_extra_texts_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_file_list_screen_list_file_list_extra_texts_main_default, &CH_Font_12);
	lv_style_set_text_opa(&style_file_list_screen_list_file_list_extra_texts_main_default, 255);
	lv_style_set_radius(&style_file_list_screen_list_file_list_extra_texts_main_default, 3);
	lv_style_set_transform_width(&style_file_list_screen_list_file_list_extra_texts_main_default, 0);
	lv_style_set_bg_opa(&style_file_list_screen_list_file_list_extra_texts_main_default, 255);
	lv_style_set_bg_color(&style_file_list_screen_list_file_list_extra_texts_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_file_list_screen_list_file_list_extra_texts_main_default, LV_GRAD_DIR_NONE);

	//Write codes file_list_screen_ta_file_content
	ui->file_list_screen_ta_file_content = lv_textarea_create(ui->file_list_screen);
	lv_textarea_set_text(ui->file_list_screen_ta_file_content, "Hello World");
	lv_textarea_set_placeholder_text(ui->file_list_screen_ta_file_content, "");
	lv_textarea_set_password_bullet(ui->file_list_screen_ta_file_content, "*");
	lv_textarea_set_password_mode(ui->file_list_screen_ta_file_content, false);
	lv_textarea_set_one_line(ui->file_list_screen_ta_file_content, false);
	lv_textarea_set_accepted_chars(ui->file_list_screen_ta_file_content, "");
	lv_textarea_set_max_length(ui->file_list_screen_ta_file_content, 32);
	lv_obj_set_pos(ui->file_list_screen_ta_file_content, 340, 60);
	lv_obj_set_size(ui->file_list_screen_ta_file_content, 420, 320);

	//Write style for file_list_screen_ta_file_content, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->file_list_screen_ta_file_content, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_ta_file_content, &CH_Font_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_ta_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->file_list_screen_ta_file_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_ta_file_content, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->file_list_screen_ta_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->file_list_screen_ta_file_content, lv_color_hex(0xEEEEEE), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->file_list_screen_ta_file_content, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->file_list_screen_ta_file_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->file_list_screen_ta_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->file_list_screen_ta_file_content, lv_color_hex(0xe6e6e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->file_list_screen_ta_file_content, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_ta_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->file_list_screen_ta_file_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->file_list_screen_ta_file_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->file_list_screen_ta_file_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_ta_file_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for file_list_screen_ta_file_content, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->file_list_screen_ta_file_content, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->file_list_screen_ta_file_content, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->file_list_screen_ta_file_content, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_ta_file_content, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write codes file_list_screen_label_file_list_text
	ui->file_list_screen_label_file_list_text = lv_label_create(ui->file_list_screen);
	lv_label_set_text(ui->file_list_screen_label_file_list_text, "文件列表：");
	lv_label_set_long_mode(ui->file_list_screen_label_file_list_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->file_list_screen_label_file_list_text, 20, 40);
	lv_obj_set_size(ui->file_list_screen_label_file_list_text, 100, 20);

	//Write style for file_list_screen_label_file_list_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->file_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_label_file_list_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_label_file_list_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_label_file_list_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->file_list_screen_label_file_list_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->file_list_screen_label_file_list_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_label_file_list_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->file_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->file_list_screen_label_file_list_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->file_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->file_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->file_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_label_file_list_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_label_file_content_text
	ui->file_list_screen_label_file_content_text = lv_label_create(ui->file_list_screen);
	lv_label_set_text(ui->file_list_screen_label_file_content_text, "文件内容：");
	lv_label_set_long_mode(ui->file_list_screen_label_file_content_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->file_list_screen_label_file_content_text, 340, 40);
	lv_obj_set_size(ui->file_list_screen_label_file_content_text, 100, 20);

	//Write style for file_list_screen_label_file_content_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->file_list_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_label_file_content_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_label_file_content_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_label_file_content_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->file_list_screen_label_file_content_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->file_list_screen_label_file_content_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_label_file_content_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->file_list_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->file_list_screen_label_file_content_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->file_list_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->file_list_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->file_list_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_label_file_operator_text
	ui->file_list_screen_label_file_operator_text = lv_label_create(ui->file_list_screen);
	lv_label_set_text(ui->file_list_screen_label_file_operator_text, "文件操作：");
	lv_label_set_long_mode(ui->file_list_screen_label_file_operator_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->file_list_screen_label_file_operator_text, 347, 395);
	lv_obj_set_size(ui->file_list_screen_label_file_operator_text, 100, 20);

	//Write style for file_list_screen_label_file_operator_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->file_list_screen_label_file_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_label_file_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_label_file_operator_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_label_file_operator_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_label_file_operator_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->file_list_screen_label_file_operator_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->file_list_screen_label_file_operator_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_label_file_operator_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->file_list_screen_label_file_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->file_list_screen_label_file_operator_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->file_list_screen_label_file_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->file_list_screen_label_file_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->file_list_screen_label_file_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_label_file_operator_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_btn_create_file
	ui->file_list_screen_btn_create_file = lv_btn_create(ui->file_list_screen);
	ui->file_list_screen_btn_create_file_label = lv_label_create(ui->file_list_screen_btn_create_file);
	lv_label_set_text(ui->file_list_screen_btn_create_file_label, "新建文件");
	lv_label_set_long_mode(ui->file_list_screen_btn_create_file_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->file_list_screen_btn_create_file_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->file_list_screen_btn_create_file, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->file_list_screen_btn_create_file_label, LV_PCT(100));
	lv_obj_set_pos(ui->file_list_screen_btn_create_file, 352, 426);
	lv_obj_set_size(ui->file_list_screen_btn_create_file, 80, 30);

	//Write style for file_list_screen_btn_create_file, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->file_list_screen_btn_create_file, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->file_list_screen_btn_create_file, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->file_list_screen_btn_create_file, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->file_list_screen_btn_create_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_btn_create_file, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_btn_create_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_btn_create_file, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_btn_create_file, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_btn_create_file, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_btn_create_file, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_btn_delete_file
	ui->file_list_screen_btn_delete_file = lv_btn_create(ui->file_list_screen);
	ui->file_list_screen_btn_delete_file_label = lv_label_create(ui->file_list_screen_btn_delete_file);
	lv_label_set_text(ui->file_list_screen_btn_delete_file_label, "删除文件");
	lv_label_set_long_mode(ui->file_list_screen_btn_delete_file_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->file_list_screen_btn_delete_file_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->file_list_screen_btn_delete_file, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->file_list_screen_btn_delete_file_label, LV_PCT(100));
	lv_obj_set_pos(ui->file_list_screen_btn_delete_file, 511, 426);
	lv_obj_set_size(ui->file_list_screen_btn_delete_file, 80, 30);

	//Write style for file_list_screen_btn_delete_file, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->file_list_screen_btn_delete_file, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->file_list_screen_btn_delete_file, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->file_list_screen_btn_delete_file, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->file_list_screen_btn_delete_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_btn_delete_file, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_btn_delete_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_btn_delete_file, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_btn_delete_file, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_btn_delete_file, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_btn_delete_file, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_btn_edit_file
	ui->file_list_screen_btn_edit_file = lv_btn_create(ui->file_list_screen);
	ui->file_list_screen_btn_edit_file_label = lv_label_create(ui->file_list_screen_btn_edit_file);
	lv_label_set_text(ui->file_list_screen_btn_edit_file_label, "修改文件");
	lv_label_set_long_mode(ui->file_list_screen_btn_edit_file_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->file_list_screen_btn_edit_file_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->file_list_screen_btn_edit_file, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->file_list_screen_btn_edit_file_label, LV_PCT(100));
	lv_obj_set_pos(ui->file_list_screen_btn_edit_file, 670, 426);
	lv_obj_set_size(ui->file_list_screen_btn_edit_file, 80, 30);

	//Write style for file_list_screen_btn_edit_file, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->file_list_screen_btn_edit_file, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->file_list_screen_btn_edit_file, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->file_list_screen_btn_edit_file, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->file_list_screen_btn_edit_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_btn_edit_file, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_btn_edit_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_btn_edit_file, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_btn_edit_file, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_btn_edit_file, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_btn_edit_file, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_btn_ret_prev_level
	ui->file_list_screen_btn_ret_prev_level = lv_btn_create(ui->file_list_screen);
	ui->file_list_screen_btn_ret_prev_level_label = lv_label_create(ui->file_list_screen_btn_ret_prev_level);
	lv_label_set_text(ui->file_list_screen_btn_ret_prev_level_label, "返回上一级");
	lv_label_set_long_mode(ui->file_list_screen_btn_ret_prev_level_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->file_list_screen_btn_ret_prev_level_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->file_list_screen_btn_ret_prev_level, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->file_list_screen_btn_ret_prev_level_label, LV_PCT(100));
	lv_obj_set_pos(ui->file_list_screen_btn_ret_prev_level, 20, 4);
	lv_obj_set_size(ui->file_list_screen_btn_ret_prev_level, 100, 30);

	//Write style for file_list_screen_btn_ret_prev_level, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->file_list_screen_btn_ret_prev_level, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->file_list_screen_btn_ret_prev_level, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->file_list_screen_btn_ret_prev_level, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->file_list_screen_btn_ret_prev_level, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_btn_ret_prev_level, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_btn_ret_prev_level, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_btn_ret_prev_level, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_btn_ret_prev_level, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_btn_ret_prev_level, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_btn_ret_prev_level, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_label_path_text
	ui->file_list_screen_label_path_text = lv_label_create(ui->file_list_screen);
	lv_label_set_text(ui->file_list_screen_label_path_text, "文件路经：");
	lv_label_set_long_mode(ui->file_list_screen_label_path_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->file_list_screen_label_path_text, 130, 9);
	lv_obj_set_size(ui->file_list_screen_label_path_text, 100, 20);

	//Write style for file_list_screen_label_path_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->file_list_screen_label_path_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_label_path_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_label_path_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_label_path_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_label_path_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->file_list_screen_label_path_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->file_list_screen_label_path_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_label_path_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->file_list_screen_label_path_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->file_list_screen_label_path_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->file_list_screen_label_path_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->file_list_screen_label_path_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->file_list_screen_label_path_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_label_path_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_label_path
	ui->file_list_screen_label_path = lv_label_create(ui->file_list_screen);
	lv_label_set_text(ui->file_list_screen_label_path, "0:/");
	lv_label_set_long_mode(ui->file_list_screen_label_path, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->file_list_screen_label_path, 230, 9);
	lv_obj_set_size(ui->file_list_screen_label_path, 500, 20);

	//Write style for file_list_screen_label_path, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->file_list_screen_label_path, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_label_path, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->file_list_screen_label_path, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->file_list_screen_label_path, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->file_list_screen_label_path, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->file_list_screen_label_path, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->file_list_screen_label_path, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->file_list_screen_label_path, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->file_list_screen_label_path, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->file_list_screen_label_path, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->file_list_screen_label_path, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->file_list_screen_label_path, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->file_list_screen_label_path, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->file_list_screen_label_path, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes file_list_screen_img_file_content
	ui->file_list_screen_img_file_content = lv_img_create(ui->file_list_screen);
	lv_obj_add_flag(ui->file_list_screen_img_file_content, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_pivot(ui->file_list_screen_img_file_content, 50,50);
	lv_img_set_angle(ui->file_list_screen_img_file_content, 0);
	lv_obj_set_pos(ui->file_list_screen_img_file_content, 347, 60);
	lv_obj_set_size(ui->file_list_screen_img_file_content, 410, 320);

	//Write style for file_list_screen_img_file_content, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_img_recolor_opa(ui->file_list_screen_img_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_img_opa(ui->file_list_screen_img_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->file_list_screen_img_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_clip_corner(ui->file_list_screen_img_file_content, true, LV_PART_MAIN|LV_STATE_DEFAULT);

	//The custom code of file_list_screen.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->file_list_screen);

	//Init events for screen.
	events_init_file_list_screen(ui);
}
