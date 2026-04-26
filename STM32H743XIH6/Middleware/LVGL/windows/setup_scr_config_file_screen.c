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

void setup_scr_config_file_screen(lv_ui *ui)
{
	//Write codes config_file_screen
	ui->config_file_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->config_file_screen, 800, 480);
	lv_obj_set_scrollbar_mode(ui->config_file_screen, LV_SCROLLBAR_MODE_OFF);

	//Write style for config_file_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->config_file_screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_list_config_file_list
	ui->config_file_screen_list_config_file_list = lv_list_create(ui->config_file_screen);
	ui->config_file_screen_list_config_file_list_item0 = lv_list_add_btn(ui->config_file_screen_list_config_file_list, LV_SYMBOL_FILE, "file1");
	lv_obj_set_pos(ui->config_file_screen_list_config_file_list, 20, 60);
	lv_obj_set_size(ui->config_file_screen_list_config_file_list, 300, 400);
	lv_obj_set_scrollbar_mode(ui->config_file_screen_list_config_file_list, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for &style_config_file_screen_list_config_file_list_main_main_default
	static lv_style_t style_config_file_screen_list_config_file_list_main_main_default;
	ui_init_style(&style_config_file_screen_list_config_file_list_main_main_default);
	
	lv_style_set_pad_top(&style_config_file_screen_list_config_file_list_main_main_default, 5);
	lv_style_set_pad_left(&style_config_file_screen_list_config_file_list_main_main_default, 5);
	lv_style_set_pad_right(&style_config_file_screen_list_config_file_list_main_main_default, 5);
	lv_style_set_pad_bottom(&style_config_file_screen_list_config_file_list_main_main_default, 5);
	lv_style_set_bg_opa(&style_config_file_screen_list_config_file_list_main_main_default, 255);
	lv_style_set_bg_color(&style_config_file_screen_list_config_file_list_main_main_default, lv_color_hex(0xEEEEEE));
	lv_style_set_bg_grad_dir(&style_config_file_screen_list_config_file_list_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_config_file_screen_list_config_file_list_main_main_default, 1);
	lv_style_set_border_opa(&style_config_file_screen_list_config_file_list_main_main_default, 255);
	lv_style_set_border_color(&style_config_file_screen_list_config_file_list_main_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_config_file_screen_list_config_file_list_main_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_config_file_screen_list_config_file_list_main_main_default, 3);
	lv_style_set_shadow_width(&style_config_file_screen_list_config_file_list_main_main_default, 0);
	lv_obj_add_style(ui->config_file_screen_list_config_file_list, &style_config_file_screen_list_config_file_list_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_config_file_screen_list_config_file_list_main_scrollbar_default
	static lv_style_t style_config_file_screen_list_config_file_list_main_scrollbar_default;
	ui_init_style(&style_config_file_screen_list_config_file_list_main_scrollbar_default);
	
	lv_style_set_radius(&style_config_file_screen_list_config_file_list_main_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_config_file_screen_list_config_file_list_main_scrollbar_default, 255);
	lv_style_set_bg_color(&style_config_file_screen_list_config_file_list_main_scrollbar_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_config_file_screen_list_config_file_list_main_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(ui->config_file_screen_list_config_file_list, &style_config_file_screen_list_config_file_list_main_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_config_file_screen_list_config_file_list_extra_btns_main_default
	static lv_style_t style_config_file_screen_list_config_file_list_extra_btns_main_default;
	ui_init_style(&style_config_file_screen_list_config_file_list_extra_btns_main_default);
	
	lv_style_set_pad_top(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 5);
	lv_style_set_pad_left(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 5);
	lv_style_set_pad_right(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 5);
	lv_style_set_pad_bottom(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 5);
	lv_style_set_border_width(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 0);
	lv_style_set_text_color(&style_config_file_screen_list_config_file_list_extra_btns_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_config_file_screen_list_config_file_list_extra_btns_main_default, &CH_Font_12);
	lv_style_set_text_opa(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 255);
	lv_style_set_radius(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 3);
	lv_style_set_bg_opa(&style_config_file_screen_list_config_file_list_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_config_file_screen_list_config_file_list_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_config_file_screen_list_config_file_list_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(ui->config_file_screen_list_config_file_list_item0, &style_config_file_screen_list_config_file_list_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_config_file_screen_list_config_file_list_extra_texts_main_default
	static lv_style_t style_config_file_screen_list_config_file_list_extra_texts_main_default;
	ui_init_style(&style_config_file_screen_list_config_file_list_extra_texts_main_default);
	
	lv_style_set_pad_top(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 5);
	lv_style_set_pad_left(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 5);
	lv_style_set_pad_right(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 5);
	lv_style_set_pad_bottom(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 5);
	lv_style_set_border_width(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 0);
	lv_style_set_text_color(&style_config_file_screen_list_config_file_list_extra_texts_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_config_file_screen_list_config_file_list_extra_texts_main_default, &CH_Font_12);
	lv_style_set_text_opa(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 255);
	lv_style_set_radius(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 3);
	lv_style_set_transform_width(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 0);
	lv_style_set_bg_opa(&style_config_file_screen_list_config_file_list_extra_texts_main_default, 255);
	lv_style_set_bg_color(&style_config_file_screen_list_config_file_list_extra_texts_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_config_file_screen_list_config_file_list_extra_texts_main_default, LV_GRAD_DIR_NONE);

	//Write codes config_file_screen_label_file_content_text
	ui->config_file_screen_label_file_content_text = lv_label_create(ui->config_file_screen);
	lv_label_set_text(ui->config_file_screen_label_file_content_text, "文件列表：");
	lv_label_set_long_mode(ui->config_file_screen_label_file_content_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->config_file_screen_label_file_content_text, 20, 40);
	lv_obj_set_size(ui->config_file_screen_label_file_content_text, 100, 20);

	//Write style for config_file_screen_label_file_content_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->config_file_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_label_file_content_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_label_file_content_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_label_file_content_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->config_file_screen_label_file_content_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->config_file_screen_label_file_content_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_label_file_content_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->config_file_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->config_file_screen_label_file_content_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->config_file_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->config_file_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->config_file_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_label_file_content_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_label_file_content
	ui->config_file_screen_label_file_content = lv_label_create(ui->config_file_screen);
	lv_label_set_text(ui->config_file_screen_label_file_content, "文件内容：");
	lv_label_set_long_mode(ui->config_file_screen_label_file_content, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->config_file_screen_label_file_content, 340, 40);
	lv_obj_set_size(ui->config_file_screen_label_file_content, 100, 20);

	//Write style for config_file_screen_label_file_content, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->config_file_screen_label_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_label_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_label_file_content, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_label_file_content, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_label_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->config_file_screen_label_file_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->config_file_screen_label_file_content, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_label_file_content, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->config_file_screen_label_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->config_file_screen_label_file_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->config_file_screen_label_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->config_file_screen_label_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->config_file_screen_label_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_label_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_label_file_operator
	ui->config_file_screen_label_file_operator = lv_label_create(ui->config_file_screen);
	lv_label_set_text(ui->config_file_screen_label_file_operator, "文件操作：");
	lv_label_set_long_mode(ui->config_file_screen_label_file_operator, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->config_file_screen_label_file_operator, 347, 395);
	lv_obj_set_size(ui->config_file_screen_label_file_operator, 100, 20);

	//Write style for config_file_screen_label_file_operator, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->config_file_screen_label_file_operator, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_label_file_operator, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_label_file_operator, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_label_file_operator, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_label_file_operator, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->config_file_screen_label_file_operator, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->config_file_screen_label_file_operator, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_label_file_operator, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->config_file_screen_label_file_operator, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->config_file_screen_label_file_operator, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->config_file_screen_label_file_operator, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->config_file_screen_label_file_operator, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->config_file_screen_label_file_operator, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_label_file_operator, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_btn_add_config
	ui->config_file_screen_btn_add_config = lv_btn_create(ui->config_file_screen);
	ui->config_file_screen_btn_add_config_label = lv_label_create(ui->config_file_screen_btn_add_config);
	lv_label_set_text(ui->config_file_screen_btn_add_config_label, "新建配置");
	lv_label_set_long_mode(ui->config_file_screen_btn_add_config_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->config_file_screen_btn_add_config_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->config_file_screen_btn_add_config, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->config_file_screen_btn_add_config_label, LV_PCT(100));
	lv_obj_set_pos(ui->config_file_screen_btn_add_config, 353, 426);
	lv_obj_set_size(ui->config_file_screen_btn_add_config, 80, 30);

	//Write style for config_file_screen_btn_add_config, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->config_file_screen_btn_add_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen_btn_add_config, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen_btn_add_config, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->config_file_screen_btn_add_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_btn_add_config, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_btn_add_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_btn_add_config, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_btn_add_config, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_btn_add_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_btn_add_config, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_btn_delete_config
	ui->config_file_screen_btn_delete_config = lv_btn_create(ui->config_file_screen);
	ui->config_file_screen_btn_delete_config_label = lv_label_create(ui->config_file_screen_btn_delete_config);
	lv_label_set_text(ui->config_file_screen_btn_delete_config_label, "删除配置");
	lv_label_set_long_mode(ui->config_file_screen_btn_delete_config_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->config_file_screen_btn_delete_config_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->config_file_screen_btn_delete_config, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->config_file_screen_btn_delete_config_label, LV_PCT(100));
	lv_obj_set_pos(ui->config_file_screen_btn_delete_config, 465, 426);
	lv_obj_set_size(ui->config_file_screen_btn_delete_config, 80, 30);

	//Write style for config_file_screen_btn_delete_config, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->config_file_screen_btn_delete_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen_btn_delete_config, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen_btn_delete_config, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->config_file_screen_btn_delete_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_btn_delete_config, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_btn_delete_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_btn_delete_config, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_btn_delete_config, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_btn_delete_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_btn_delete_config, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_btn_replace_config
	ui->config_file_screen_btn_replace_config = lv_btn_create(ui->config_file_screen);
	ui->config_file_screen_btn_replace_config_label = lv_label_create(ui->config_file_screen_btn_replace_config);
	lv_label_set_text(ui->config_file_screen_btn_replace_config_label, "覆盖配置");
	lv_label_set_long_mode(ui->config_file_screen_btn_replace_config_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->config_file_screen_btn_replace_config_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->config_file_screen_btn_replace_config, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->config_file_screen_btn_replace_config_label, LV_PCT(100));
	lv_obj_set_pos(ui->config_file_screen_btn_replace_config, 578, 426);
	lv_obj_set_size(ui->config_file_screen_btn_replace_config, 80, 30);

	//Write style for config_file_screen_btn_replace_config, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->config_file_screen_btn_replace_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen_btn_replace_config, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen_btn_replace_config, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->config_file_screen_btn_replace_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_btn_replace_config, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_btn_replace_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_btn_replace_config, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_btn_replace_config, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_btn_replace_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_btn_replace_config, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_btn_load_config
	ui->config_file_screen_btn_load_config = lv_btn_create(ui->config_file_screen);
	ui->config_file_screen_btn_load_config_label = lv_label_create(ui->config_file_screen_btn_load_config);
	lv_label_set_text(ui->config_file_screen_btn_load_config_label, "加载配置");
	lv_label_set_long_mode(ui->config_file_screen_btn_load_config_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->config_file_screen_btn_load_config_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->config_file_screen_btn_load_config, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->config_file_screen_btn_load_config_label, LV_PCT(100));
	lv_obj_set_pos(ui->config_file_screen_btn_load_config, 691, 426);
	lv_obj_set_size(ui->config_file_screen_btn_load_config, 80, 30);

	//Write style for config_file_screen_btn_load_config, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->config_file_screen_btn_load_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen_btn_load_config, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen_btn_load_config, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->config_file_screen_btn_load_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_btn_load_config, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_btn_load_config, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_btn_load_config, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_btn_load_config, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_btn_load_config, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_btn_load_config, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_btn_prev_screen
	ui->config_file_screen_btn_prev_screen = lv_btn_create(ui->config_file_screen);
	ui->config_file_screen_btn_prev_screen_label = lv_label_create(ui->config_file_screen_btn_prev_screen);
	lv_label_set_text(ui->config_file_screen_btn_prev_screen_label, "返回上一级");
	lv_label_set_long_mode(ui->config_file_screen_btn_prev_screen_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->config_file_screen_btn_prev_screen_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->config_file_screen_btn_prev_screen, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->config_file_screen_btn_prev_screen_label, LV_PCT(100));
	lv_obj_set_pos(ui->config_file_screen_btn_prev_screen, 20, 5);
	lv_obj_set_size(ui->config_file_screen_btn_prev_screen, 100, 30);

	//Write style for config_file_screen_btn_prev_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->config_file_screen_btn_prev_screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen_btn_prev_screen, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen_btn_prev_screen, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->config_file_screen_btn_prev_screen, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_btn_prev_screen, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_btn_prev_screen, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->config_file_screen_btn_prev_screen, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_btn_prev_screen, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_btn_prev_screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_btn_prev_screen, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_cont_table_file_content
	ui->config_file_screen_cont_table_file_content = lv_obj_create(ui->config_file_screen);
	lv_obj_set_pos(ui->config_file_screen_cont_table_file_content, 340, 60);
	lv_obj_set_size(ui->config_file_screen_cont_table_file_content, 430, 330);
	lv_obj_set_scrollbar_mode(ui->config_file_screen_cont_table_file_content, LV_SCROLLBAR_MODE_AUTO);

	//Write style for config_file_screen_cont_table_file_content, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->config_file_screen_cont_table_file_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->config_file_screen_cont_table_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->config_file_screen_cont_table_file_content, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->config_file_screen_cont_table_file_content, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_cont_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->config_file_screen_cont_table_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen_cont_table_file_content, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen_cont_table_file_content, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->config_file_screen_cont_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->config_file_screen_cont_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->config_file_screen_cont_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->config_file_screen_cont_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_cont_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes config_file_screen_table_file_content
	ui->config_file_screen_table_file_content = lv_table_create(ui->config_file_screen_cont_table_file_content);
	lv_table_set_col_cnt(ui->config_file_screen_table_file_content,1);
	lv_table_set_row_cnt(ui->config_file_screen_table_file_content,1);
	lv_table_set_cell_value(ui->config_file_screen_table_file_content,0,0,"EMPTY");
	lv_obj_set_pos(ui->config_file_screen_table_file_content, 0, 0);
	lv_obj_set_scrollbar_mode(ui->config_file_screen_table_file_content, LV_SCROLLBAR_MODE_OFF);

	//Write style for config_file_screen_table_file_content, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_pad_top(ui->config_file_screen_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->config_file_screen_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->config_file_screen_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->config_file_screen_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->config_file_screen_table_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->config_file_screen_table_file_content, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->config_file_screen_table_file_content, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->config_file_screen_table_file_content, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->config_file_screen_table_file_content, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->config_file_screen_table_file_content, lv_color_hex(0xd5dee6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->config_file_screen_table_file_content, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->config_file_screen_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->config_file_screen_table_file_content, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for config_file_screen_table_file_content, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->config_file_screen_table_file_content, lv_color_hex(0x393c41), LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->config_file_screen_table_file_content, &CH_Font_12, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->config_file_screen_table_file_content, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->config_file_screen_table_file_content, LV_TEXT_ALIGN_CENTER, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->config_file_screen_table_file_content, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->config_file_screen_table_file_content, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->config_file_screen_table_file_content, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->config_file_screen_table_file_content, lv_color_hex(0xd5dee6), LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->config_file_screen_table_file_content, LV_BORDER_SIDE_FULL, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->config_file_screen_table_file_content, 10, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->config_file_screen_table_file_content, 10, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->config_file_screen_table_file_content, 10, LV_PART_ITEMS|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->config_file_screen_table_file_content, 10, LV_PART_ITEMS|LV_STATE_DEFAULT);

	//The custom code of config_file_screen.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->config_file_screen);

	//Init events for screen.
	events_init_config_file_screen(ui);
}
