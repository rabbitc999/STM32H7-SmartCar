/*
* Copyright 2026 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include "gui.h"
#include <stdio.h>
#include "gui_guider.h"
#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "gg_external_data.h"
#endif

lv_ui guider_ui = { 0 };

void lv_update_data(lv_timer_t * timer);

void ui_init_style(lv_style_t * style)
{
	if (style->prop_cnt > 1)
		lv_style_reset(style);
	else
		lv_style_init(style);
}

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_scr_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del)
{
	lv_obj_t * act_scr = lv_scr_act();

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
	if(auto_del) {
		gg_edata_task_clear(act_scr);
	}
#endif
	if (auto_del && is_clean) {
		lv_obj_clean(act_scr);
	}
	if (new_scr_del) {
		setup_scr(ui);
	}
	lv_scr_load_anim(*new_scr, anim_type, time, delay, auto_del);
	*old_scr_del = auto_del;
}

void ui_animation(void * var, int32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                       uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                       lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb)
{
	lv_anim_t anim;
	lv_anim_init(&anim);
	lv_anim_set_var(&anim, var);
	lv_anim_set_exec_cb(&anim, exec_cb);
	lv_anim_set_values(&anim, start_value, end_value);
	lv_anim_set_time(&anim, duration);
	lv_anim_set_delay(&anim, delay);
	lv_anim_set_path_cb(&anim, path_cb);
	lv_anim_set_repeat_count(&anim, repeat_cnt);
	lv_anim_set_repeat_delay(&anim, repeat_delay);
	lv_anim_set_playback_time(&anim, playback_time);
	lv_anim_set_playback_delay(&anim, playback_delay);
	lv_anim_start(&anim);
}

void init_scr_del_flag(lv_ui *ui)
{
	ui->main_screen_del = true;
	ui->menu_screen_del = true;
}

extern GUI_PolarGraph_T s_polarGraph;

#define LCD_WIDTH     800
#define LCD_HEIGHT    480
#define LCD_PIX_SIZE  2

extern LTDC_HandleTypeDef hltdc;                                  // LTDC句柄

#define LVGL_BUFFER_SIZE  (LCD_WIDTH * LCD_HEIGHT * LCD_PIX_SIZE)
#define MAP_BUFFER_ADDR   (SDRAM_BANK_ADDR + LVGL_BUFFER_SIZE * 3)  // 显示缓冲区地址

GUI_MemoryDevice_T g_LvglMapMemPainter; // 绘图器句柄

void setup_ui(lv_ui *ui)
{
	init_scr_del_flag(ui);
	setup_scr_main_screen(ui);
	lv_scr_load(ui->main_screen);

    /* 创建定时器，每200ms更新一次数据 */
    lv_timer_create(lv_update_data, 200, NULL);
    
    /* 更新极坐标GUI图片 */
    s_polarGraph.Width = 300;
    s_polarGraph.Height = 300;
    s_polarGraph.showInBuffer = 1;
    s_polarGraph.fixedBaseRadius = 3000;
    
    /* 设置环 */
    float ringRadii[] = {0.25f, 0.5f, 0.75f, 1.0f};
    uint16_t ringColors[] = {GUI_GRAY, GUI_GRAY, GUI_GRAY, GUI_WHITE};
    const char *ringLabels[] = {"0.25", "0.5", "0.75", "1.0"};
    
    GUI_PolarGraphSetRings(&s_polarGraph, ringRadii, ringColors, ringLabels, 4);
    
    /* 初始化电机图表缓冲区 */
    GUI_PolarGraphInit(&s_polarGraph);
    
    /* 初始化地图区域 */
    GUI_MemoryPainter_Init(&g_LvglMapMemPainter, (uint16_t*)MAP_BUFFER_ADDR, 760, 350);
}
