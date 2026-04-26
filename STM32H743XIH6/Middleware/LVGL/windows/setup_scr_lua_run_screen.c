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

void setup_scr_lua_run_screen(lv_ui *ui)
{
	//Write codes lua_run_screen
	ui->lua_run_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->lua_run_screen, 800, 480);
	lv_obj_set_scrollbar_mode(ui->lua_run_screen, LV_SCROLLBAR_MODE_OFF);

	//Write style for lua_run_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_run_screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_run_screen, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_run_screen, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_run_screen_label_lua_file
	ui->lua_run_screen_label_lua_file = lv_label_create(ui->lua_run_screen);
	lv_label_set_text(ui->lua_run_screen_label_lua_file, "0:/");
	lv_label_set_long_mode(ui->lua_run_screen_label_lua_file, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_run_screen_label_lua_file, 230, 9);
	lv_obj_set_size(ui->lua_run_screen_label_lua_file, 500, 20);

	//Write style for lua_run_screen_label_lua_file, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_run_screen_label_lua_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_run_screen_label_lua_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_run_screen_label_lua_file, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_run_screen_label_lua_file, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_run_screen_label_lua_file, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_run_screen_label_lua_file, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_run_screen_label_lua_file, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_run_screen_label_lua_file, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_run_screen_label_lua_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_run_screen_label_lua_file, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_run_screen_label_lua_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_run_screen_label_lua_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_run_screen_label_lua_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_run_screen_label_lua_file, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_run_screen_label_lua_file_text
	ui->lua_run_screen_label_lua_file_text = lv_label_create(ui->lua_run_screen);
	lv_label_set_text(ui->lua_run_screen_label_lua_file_text, "脚本文件：");
	lv_label_set_long_mode(ui->lua_run_screen_label_lua_file_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_run_screen_label_lua_file_text, 130, 9);
	lv_obj_set_size(ui->lua_run_screen_label_lua_file_text, 100, 20);

	//Write style for lua_run_screen_label_lua_file_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_run_screen_label_lua_file_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_run_screen_label_lua_file_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_run_screen_label_lua_file_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_run_screen_label_lua_file_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_run_screen_label_lua_file_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_run_screen_label_lua_file_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_run_screen_label_lua_file_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_run_screen_label_lua_file_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_run_screen_label_lua_file_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_run_screen_label_lua_file_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_run_screen_label_lua_file_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_run_screen_label_lua_file_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_run_screen_label_lua_file_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_run_screen_label_lua_file_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_run_screen_btn_exit_func
	ui->lua_run_screen_btn_exit_func = lv_btn_create(ui->lua_run_screen);
	ui->lua_run_screen_btn_exit_func_label = lv_label_create(ui->lua_run_screen_btn_exit_func);
	lv_label_set_text(ui->lua_run_screen_btn_exit_func_label, "退出运行");
	lv_label_set_long_mode(ui->lua_run_screen_btn_exit_func_label, LV_LABEL_LONG_WRAP);
	lv_obj_align(ui->lua_run_screen_btn_exit_func_label, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_pad_all(ui->lua_run_screen_btn_exit_func, 0, LV_STATE_DEFAULT);
	lv_obj_set_width(ui->lua_run_screen_btn_exit_func_label, LV_PCT(100));
	lv_obj_set_pos(ui->lua_run_screen_btn_exit_func, 20, 4);
	lv_obj_set_size(ui->lua_run_screen_btn_exit_func, 100, 30);

	//Write style for lua_run_screen_btn_exit_func, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_text_color(ui->lua_run_screen_btn_exit_func, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_run_screen_btn_exit_func, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_run_screen_btn_exit_func, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_run_screen_btn_exit_func, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_run_screen_btn_exit_func, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_run_screen_btn_exit_func, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_run_screen_btn_exit_func, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui->lua_run_screen_btn_exit_func, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_run_screen_btn_exit_func, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_run_screen_btn_exit_func, 5, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_run_screen_label_run_state
	ui->lua_run_screen_label_run_state = lv_label_create(ui->lua_run_screen);
	lv_label_set_text(ui->lua_run_screen_label_run_state, "正常运行");
	lv_label_set_long_mode(ui->lua_run_screen_label_run_state, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_run_screen_label_run_state, 230, 48);
	lv_obj_set_size(ui->lua_run_screen_label_run_state, 500, 20);

	//Write style for lua_run_screen_label_run_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_run_screen_label_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_run_screen_label_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_run_screen_label_run_state, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_run_screen_label_run_state, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_run_screen_label_run_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_run_screen_label_run_state, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_run_screen_label_run_state, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_run_screen_label_run_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_run_screen_label_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_run_screen_label_run_state, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_run_screen_label_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_run_screen_label_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_run_screen_label_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_run_screen_label_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes lua_run_screen_label_run_state_text
	ui->lua_run_screen_label_run_state_text = lv_label_create(ui->lua_run_screen);
	lv_label_set_text(ui->lua_run_screen_label_run_state_text, "运行状态：");
	lv_label_set_long_mode(ui->lua_run_screen_label_run_state_text, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->lua_run_screen_label_run_state_text, 130, 48);
	lv_obj_set_size(ui->lua_run_screen_label_run_state_text, 100, 20);

	//Write style for lua_run_screen_label_run_state_text, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_run_screen_label_run_state_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_run_screen_label_run_state_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_run_screen_label_run_state_text, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_run_screen_label_run_state_text, &CH_Font_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_run_screen_label_run_state_text, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_run_screen_label_run_state_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->lua_run_screen_label_run_state_text, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_run_screen_label_run_state_text, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_run_screen_label_run_state_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_run_screen_label_run_state_text, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_run_screen_label_run_state_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->lua_run_screen_label_run_state_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_run_screen_label_run_state_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_run_screen_label_run_state_text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

//	//Write codes lua_run_screen_canvas_lua_screen
//	ui->lua_run_screen_canvas_lua_screen = lv_canvas_create(ui->lua_run_screen);
////	static lv_color_t buf_lua_run_screen_canvas_lua_screen[760*360*4];
////	lv_canvas_set_buffer(ui->lua_run_screen_canvas_lua_screen, buf_lua_run_screen_canvas_lua_screen, 760, 360, LV_IMG_CF_TRUE_COLOR_ALPHA);
//	lv_canvas_fill_bg(ui->lua_run_screen_canvas_lua_screen, lv_color_hex(0xffffff), 255);
//	lv_obj_set_pos(ui->lua_run_screen_canvas_lua_screen, 20, 90);
//	lv_obj_set_size(ui->lua_run_screen_canvas_lua_screen, 760, 360);
//	lv_obj_set_scrollbar_mode(ui->lua_run_screen_canvas_lua_screen, LV_SCROLLBAR_MODE_OFF);

	//Write codes lua_run_screen_ta_run_state
	ui->lua_run_screen_ta_run_state = lv_textarea_create(ui->lua_run_screen);
	lv_textarea_set_text(ui->lua_run_screen_ta_run_state, "Hello World");
	lv_textarea_set_placeholder_text(ui->lua_run_screen_ta_run_state, "");
	lv_textarea_set_password_bullet(ui->lua_run_screen_ta_run_state, "*");
	lv_textarea_set_password_mode(ui->lua_run_screen_ta_run_state, false);
	lv_textarea_set_one_line(ui->lua_run_screen_ta_run_state, false);
	lv_textarea_set_accepted_chars(ui->lua_run_screen_ta_run_state, "");
	lv_textarea_set_max_length(ui->lua_run_screen_ta_run_state, 32);
	lv_obj_set_pos(ui->lua_run_screen_ta_run_state, 20, 90);
	lv_obj_set_size(ui->lua_run_screen_ta_run_state, 760, 360);

	//Write style for lua_run_screen_ta_run_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->lua_run_screen_ta_run_state, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->lua_run_screen_ta_run_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->lua_run_screen_ta_run_state, lv_color_hex(0xe6e6e6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->lua_run_screen_ta_run_state, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_run_screen_ta_run_state, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->lua_run_screen_ta_run_state, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->lua_run_screen_ta_run_state, &CH_Font_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->lua_run_screen_ta_run_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->lua_run_screen_ta_run_state, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->lua_run_screen_ta_run_state, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->lua_run_screen_ta_run_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_run_screen_ta_run_state, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_run_screen_ta_run_state, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->lua_run_screen_ta_run_state, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->lua_run_screen_ta_run_state, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->lua_run_screen_ta_run_state, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->lua_run_screen_ta_run_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for lua_run_screen_ta_run_state, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->lua_run_screen_ta_run_state, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->lua_run_screen_ta_run_state, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->lua_run_screen_ta_run_state, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->lua_run_screen_ta_run_state, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//The custom code of lua_run_screen.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->lua_run_screen);

	//Init events for screen.
	events_init_lua_run_screen(ui);
}
