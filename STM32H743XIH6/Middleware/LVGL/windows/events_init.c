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
#include "bsp_system.h"
#include "store.h"
#include "car.h"
#include "file.h"
#include "gui.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif

uint8_t g_main_screen_loaded = 0;
uint8_t g_menu_screen_loaded = 0;

static uint8_t get_uart_band_index(uint32_t baudRate)
{
    // 4800\n9600\n19200\n38400\n57600\n115200\n230400\n460800\n921600
    switch (baudRate)
    {
    case 4800: return 0;
    case 9600: return 1;
    case 19200: return 2;
    case 38400: return 3;
    case 57600: return 4;
    case 115200: return 5;
    case 230400: return 6;
    case 460800: return 7;
    case 921600: return 8;
    default: return 0;
    }
}

static uint8_t get_uart_parity_index(uint32_t baudRate)
{
    // 无校验\n奇校验\n偶校验
    switch (baudRate)
    {
    case UART_PARITY_NONE: return 0;
    case UART_PARITY_ODD: return 1;
    case UART_PARITY_EVEN: return 2;
    default: return 0;
    }
}

static uint8_t get_uart_stop_bits_index(uint32_t baudRate)
{
    // 0.5位\n1位\n1.5位\n2位
    switch (baudRate)
    {
    case UART_STOPBITS_0_5: return 0;
    case UART_STOPBITS_1: return 1;
    case UART_STOPBITS_1_5: return 2;
    case UART_STOPBITS_2: return 3;
    default: return 0;
    }
}

static uint32_t get_uart_band_value(uint8_t index)
{
    // 4800\n9600\n19200\n38400\n57600\n115200\n230400\n460800\n921600
    switch (index)
    {
    case 0: return 4800;
    case 1: return 9600;
    case 2: return 19200;
    case 3: return 38400;
    case 4: return 57600;
    case 5: return 115200;
    case 6: return 230400;
    case 7: return 460800;
    case 8: return 921600;
    default: return 9600;
    }
}

static uint32_t get_uart_parity_value(uint8_t index)
{
    // 无校验\n奇校验\n偶校验
    switch (index)
    {
    case 0: return UART_PARITY_NONE;
    case 1: return UART_PARITY_ODD;
    case 2: return UART_PARITY_EVEN;
    default: return UART_PARITY_NONE;
    }
}

static uint32_t get_uart_stop_bits_value(uint8_t index)
{
    // 0.5位\n1位\n1.5位\n2位
    switch (index)
    {
    case 0: return UART_STOPBITS_0_5;
    case 1: return UART_STOPBITS_1;
    case 2: return UART_STOPBITS_1_5;
    case 3: return UART_STOPBITS_2;
    default: return UART_STOPBITS_1;
    }
}

static void set_switch(lv_obj_t *obj, bool enable)
{
    if (enable)
    {
        lv_obj_add_state(obj, LV_STATE_CHECKED);
    }
    else
    {
        lv_obj_clear_state(obj, LV_STATE_CHECKED);
    }
}

static void main_screen_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_SCREEN_LOADED:
    {
        g_main_screen_loaded = 1;
        char utf8_buf1[128], utf8_buf2[128];
        GB2312_To_UTF8(g_ParamData.info_guiMainWinProjectTitle, utf8_buf1, 128);
        GB2312_To_UTF8(g_ParamData.info_guiMainWinProjectName, utf8_buf2, 128);
        lv_label_set_text_fmt(guider_ui.main_screen_label_info_1, "%s %s", utf8_buf1, utf8_buf2);
        GB2312_To_UTF8(g_ParamData.info_guiMainWinExtraTitle, utf8_buf1, 128);
        GB2312_To_UTF8(g_ParamData.info_guiMainWinExtraName, utf8_buf2, 128);
        lv_label_set_text_fmt(guider_ui.main_screen_label_info_2, "%s %s", utf8_buf1, utf8_buf2);
        GB2312_To_UTF8(g_ParamData.info_guiMainTitle, utf8_buf1, 128);
        lv_label_set_text_fmt(guider_ui.main_screen_label_title, "%s", utf8_buf1);
        break;
    }
    case LV_EVENT_SCREEN_UNLOADED:
    {
        g_main_screen_loaded = 0;
        break;
    }
    default:
        break;
    }
}

static void main_screen_btn_menu_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.menu_screen, guider_ui.menu_screen_del, &guider_ui.main_screen_del, setup_scr_menu_screen, LV_SCR_LOAD_ANIM_OVER_BOTTOM, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void main_screen_btn_usb_mode_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        RTC_WriteBKP(0x12341234);
        NVIC_SystemReset();
        break;
    }
    default:
        break;
    }
}

static void main_screen_btn_stop_mode_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        Car_SetMode(CAR_MODE_STOP);
        break;
    }
    default:
        break;
    }
}

static void main_screen_btn_remote_mode_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        Car_SetMode(CAR_MODE_REMOTE);
        break;
    }
    default:
        break;
    }
}

static void main_screen_btn_avoidance_mode_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        Car_SetMode(CAR_MODE_AVOIDANCE);
        break;
    }
    default:
        break;
    }
}

static void main_screen_btn_set_pos_point_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        break;
    }
    default:
        break;
    }
}

static void main_screen_btn_create_map_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        break;
    }
    default:
        break;
    }
}

void events_init_main_screen(lv_ui *ui)
{
    lv_obj_add_event_cb(ui->main_screen, main_screen_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->main_screen_btn_menu, main_screen_btn_menu_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->main_screen_btn_usb_mode, main_screen_btn_usb_mode_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->main_screen_btn_stop_mode, main_screen_btn_stop_mode_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->main_screen_btn_remote_mode, main_screen_btn_remote_mode_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->main_screen_btn_avoidance_mode, main_screen_btn_avoidance_mode_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->main_screen_btn_set_pos_point, main_screen_btn_set_pos_point_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->main_screen_btn_create_map, main_screen_btn_create_map_event_handler, LV_EVENT_ALL, ui);
}

static void menu_screen_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_SCREEN_LOADED:
    {
        g_menu_screen_loaded = 1;

        // 显示程序集信息
        char utf8_buf1[128], utf8_buf2[128];
        GB2312_To_UTF8(g_ParamData.info_guiMenuShowPcbVersion, utf8_buf1, 128);
        lv_label_set_text_fmt(guider_ui.menu_screen_label_pcb_version, "%s", utf8_buf1);
        GB2312_To_UTF8(g_ParamData.info_guiMenuShowAnother, utf8_buf1, 128);
        lv_label_set_text_fmt(guider_ui.menu_screen_label_project_another, "%s", utf8_buf1);
        GB2312_To_UTF8(g_ParamData.info_guiMenuShowProject, utf8_buf1, 128);
        lv_label_set_text_fmt(guider_ui.menu_screen_label_project_name, "%s", utf8_buf1);
        GB2312_To_UTF8(g_ParamData.info_guiMenuShowVerision, utf8_buf1, 128);
        lv_label_set_text_fmt(guider_ui.menu_screen_label_project_version, "%s", utf8_buf1);
        GB2312_To_UTF8(g_ParamData.info_guiMenuShowOrganization1, utf8_buf1, 128);
        GB2312_To_UTF8(g_ParamData.info_guiMenuShowOrganization2, utf8_buf2, 128);
        lv_label_set_text_fmt(guider_ui.menu_screen_label_project_orgization, "%s %s", utf8_buf1, utf8_buf2);

        // 初始化参数设置界面
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_x_kp, (int32_t)(g_ParamData.car_pidLocationX.Kp * 100));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_x_ki, (int32_t)(g_ParamData.car_pidLocationX.Ki * 100));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_x_kd, (int32_t)(g_ParamData.car_pidLocationX.Kd * 100));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_x_output_limit, (int32_t)(g_ParamData.car_pidLocationX.OutputLimit));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_x_int_limit, (int32_t)(g_ParamData.car_pidLocationX.IntegralLimit));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_y_kp, (int32_t)(g_ParamData.car_pidLocationY.Kp * 100));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_y_ki, (int32_t)(g_ParamData.car_pidLocationY.Ki * 100));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_y_kd, (int32_t)(g_ParamData.car_pidLocationY.Kd * 100));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_y_output_limit, (int32_t)(g_ParamData.car_pidLocationY.OutputLimit));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_loc_y_int_limit, (int32_t)(g_ParamData.car_pidLocationY.IntegralLimit));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_location_K1, (int32_t)(g_ParamData.car_slipK1 * 1000));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_location_K2, (int32_t)(g_ParamData.car_slipK2 * 1000));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_location_theta, (int32_t)(g_ParamData.car_slipTheta * 1000));
        lv_spinbox_set_value(guider_ui.menu_screen_spinbox_low_power_value, (int32_t)(g_ParamData.system_BeepVoltage * 100));
        lv_slider_set_value(guider_ui.menu_screen_slider_low_power_value, (int32_t)(g_ParamData.system_BeepVoltage * 100), LV_ANIM_OFF);

        // 开关检测
        set_switch(guider_ui.menu_screen_sw_beep_open, g_ParamData.system_BeepEnableFlag);
        set_switch(guider_ui.menu_screen_sw_low_power, g_ParamData.system_VoltageBeepFlag);
        set_switch(guider_ui.menu_screen_sw_nrf24l01, (g_ParamData.app_UseDevice & 0x03) == 0x02);
        set_switch(guider_ui.menu_screen_sw_esp8266, (g_ParamData.app_UseDevice & 0x0F) == 0x04);
        set_switch(guider_ui.menu_screen_sw_bluetooth, g_ParamData.app_UseDevice & 0x08);

        // 串口
        // 波特率： g_ParamData.uart_baudRate[COM2]
        // 校验位： g_ParamData.uart_parity[comX]
        // 停止位： g_ParamData.uart_stopBits[comX]
        // 开启命令接收: g_ParamData.cmd_receiveMode & (1 << COMX)
        // HEX命令校验模式: g_ParamData.cmd_hexStrictMode & (1 << COMX)
        set_switch(guider_ui.menu_screen_sw_com2_cmd_receive, g_ParamData.cmd_ReceiveMode & (1 << COM2));
        set_switch(guider_ui.menu_screen_sw_com2_checker, g_ParamData.cmd_hexStrictMode & (1 << COM2));
        set_switch(guider_ui.menu_screen_sw_com4_cmd_receive, g_ParamData.cmd_ReceiveMode & (1 << COM4));
        set_switch(guider_ui.menu_screen_sw_com4_checker, g_ParamData.cmd_hexStrictMode & (1 << COM4));
        set_switch(guider_ui.menu_screen_sw_com6_cmd_receive, g_ParamData.cmd_ReceiveMode & (1 << COM6));
        set_switch(guider_ui.menu_screen_sw_com6_checker, g_ParamData.cmd_hexStrictMode & (1 << COM6));
        set_switch(guider_ui.menu_screen_sw_com7_cmd_receive, g_ParamData.cmd_ReceiveMode & (1 << COM7));
        set_switch(guider_ui.menu_screen_sw_com7_checker, g_ParamData.cmd_hexStrictMode & (1 << COM7));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com2_band, get_uart_band_index(g_ParamData.uart_baudRate[COM2]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com2_parity, get_uart_parity_index(g_ParamData.uart_parity[COM2]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com2_stopbits, get_uart_stop_bits_index(g_ParamData.uart_stopBits[COM2]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com4_band, get_uart_band_index(g_ParamData.uart_baudRate[COM4]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com4_parity, get_uart_parity_index(g_ParamData.uart_parity[COM4]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com4_stopbits, get_uart_stop_bits_index(g_ParamData.uart_stopBits[COM4]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com6_band, get_uart_band_index(g_ParamData.uart_baudRate[COM6]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com6_parity, get_uart_parity_index(g_ParamData.uart_parity[COM6]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com6_stopbits, get_uart_stop_bits_index(g_ParamData.uart_stopBits[COM6]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com7_band, get_uart_band_index(g_ParamData.uart_baudRate[COM7]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com7_parity, get_uart_parity_index(g_ParamData.uart_parity[COM7]));
        lv_dropdown_set_selected(guider_ui.menu_screen_ddlist_com7_stopbits, get_uart_stop_bits_index(g_ParamData.uart_stopBits[COM7]));

        break;
    }
    case LV_EVENT_SCREEN_UNLOADED:
    {
        g_menu_screen_loaded = 0;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_btn_move_save_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        g_ParamData.car_pidLocationX.Kp = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_kp) / 100.0f;
        g_ParamData.car_pidLocationX.Ki = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_ki) / 100.0f;
        g_ParamData.car_pidLocationX.Kd = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_kd) / 100.0f;
        g_ParamData.car_pidLocationX.OutputLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_output_limit);
        g_ParamData.car_pidLocationX.IntegralLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_int_limit);
        g_ParamData.car_pidLocationY.Kp = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_kp) / 100.0f;
        g_ParamData.car_pidLocationY.Ki = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_ki) / 100.0f;
        g_ParamData.car_pidLocationY.Kd = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_kd) / 100.0f;
        g_ParamData.car_pidLocationY.OutputLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_output_limit);
        g_ParamData.car_pidLocationY.IntegralLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_int_limit);
        g_ParamData.car_slipK1 = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_location_K1) / 1000.0f;
        g_ParamData.car_slipK2 = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_location_K2) / 1000.0f;
        g_ParamData.car_slipTheta = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_location_theta) / 1000.0f;
        Param_Save(PARAM_SAVE_STRUCTURE_DATA);
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_kp_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationX.Kp = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_kp) / 100.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_ki_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationX.Ki = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_ki) / 100.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_kd_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationX.Kd = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_kd) / 100.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_output_limit_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationX.OutputLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_output_limit);
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_x_int_limit_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationX.IntegralLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_x_int_limit);
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_kp_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationY.Kp = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_kp) / 100.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_ki_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationY.Ki = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_ki) / 100.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_kd_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationY.Kd = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_kd) / 100.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_output_limit_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationY.OutputLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_output_limit);
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_loc_y_int_limit_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_Car.remote.pidLocationY.IntegralLimit = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_loc_y_int_limit);
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_location_K1_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_ParamData.car_slipK1 = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_location_K1) / 1000.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_location_K2_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_ParamData.car_slipK2 = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_location_K2) / 1000.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_location_theta_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
        g_ParamData.car_slipTheta = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_location_theta) / 1000.0f;
        break;
    }
    default:
        break;
    }
}

static void menu_screen_btn_uart_application_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        uint32_t baudRate2 = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com2_band));
        uint32_t parity2 = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com2_parity));
        uint32_t stopBits2 = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com2_stopbits));
        uint32_t baudRate4 = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com4_band));
        uint32_t parity4 = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com4_parity));
        uint32_t stopBits4 = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com4_stopbits));
        uint32_t baudRate6 = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com6_band));
        uint32_t parity6 = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com6_parity));
        uint32_t stopBits6 = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com6_stopbits));
        uint32_t baudRate7 = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com7_band));
        uint32_t parity7 = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com7_parity));
        uint32_t stopBits7 = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com7_stopbits));
        UART_SetBaudRate(COM2, baudRate2);
        UART_SetParity(COM2, parity2);
        UART_SetStopBits(COM2, stopBits2);
        UART_SetBaudRate(COM4, baudRate4);
        UART_SetParity(COM4, parity4);
        UART_SetStopBits(COM4, stopBits4);
        UART_SetBaudRate(COM6, baudRate6);
        UART_SetParity(COM6, parity6);
        UART_SetStopBits(COM6, stopBits6);
        UART_SetBaudRate(COM7, baudRate7);
        UART_SetParity(COM7, parity7);
        UART_SetStopBits(COM7, stopBits7);


        if (lv_obj_has_state(guider_ui.menu_screen_sw_com2_cmd_receive, LV_STATE_CHECKED))
        {
            g_CMD.receiveMode |= (1 << COM2);
        }
        else
        {
            g_CMD.receiveMode &= ~(1 << COM2);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com2_checker, LV_STATE_CHECKED))
        {
            g_CMD.hexStrictMode |= (1 << COM2);
        }
        else
        {
            g_CMD.hexStrictMode &= ~(1 << COM2);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com4_cmd_receive, LV_STATE_CHECKED))
        {
            g_CMD.receiveMode |= (1 << COM4);
        }
        else
        {
            g_CMD.receiveMode &= ~(1 << COM4);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com4_checker, LV_STATE_CHECKED))
        {
            g_CMD.hexStrictMode |= (1 << COM4);
        }
        else
        {
            g_CMD.hexStrictMode &= ~(1 << COM4);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com6_cmd_receive, LV_STATE_CHECKED))
        {
            g_CMD.receiveMode |= (1 << COM6);
        }
        else
        {
            g_CMD.receiveMode &= ~(1 << COM6);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com6_checker, LV_STATE_CHECKED))
        {
            g_CMD.hexStrictMode |= (1 << COM6);
        }
        else
        {
            g_CMD.hexStrictMode &= ~(1 << COM6);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com7_cmd_receive, LV_STATE_CHECKED))
        {
            g_CMD.receiveMode |= (1 << COM7);
        }
        else
        {
            g_CMD.receiveMode &= ~(1 << COM7);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com7_checker, LV_STATE_CHECKED))
        {
            g_CMD.hexStrictMode |= (1 << COM7);
        }
        else
        {
            g_CMD.hexStrictMode &= ~(1 << COM7);
        }
        break;
    }
    default:
        break;
    }
}

static void menu_screen_btn_uart_save_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        g_ParamData.uart_baudRate[COM2] = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com2_band));
        g_ParamData.uart_parity[COM2] = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com2_parity));
        g_ParamData.uart_stopBits[COM2] = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com2_stopbits));
        g_ParamData.uart_baudRate[COM4] = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com4_band));
        g_ParamData.uart_parity[COM4] = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com4_parity));
        g_ParamData.uart_stopBits[COM4] = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com4_stopbits));
        g_ParamData.uart_baudRate[COM6] = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com6_band));
        g_ParamData.uart_parity[COM6] = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com6_parity));
        g_ParamData.uart_stopBits[COM6] = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com6_stopbits));
        g_ParamData.uart_baudRate[COM7] = get_uart_band_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com7_band));
        g_ParamData.uart_parity[COM7] = get_uart_parity_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com7_parity));
        g_ParamData.uart_stopBits[COM7] = get_uart_stop_bits_value(lv_dropdown_get_selected(guider_ui.menu_screen_ddlist_com7_stopbits));

        if (lv_obj_has_state(guider_ui.menu_screen_sw_com2_cmd_receive, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_ReceiveMode |= (1 << COM2);
        }
        else
        {
            g_ParamData.cmd_ReceiveMode &= ~(1 << COM2);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com2_checker, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_hexStrictMode |= (1 << COM2);
        }
        else
        {
            g_ParamData.cmd_hexStrictMode &= ~(1 << COM2);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com4_cmd_receive, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_ReceiveMode |= (1 << COM4);
        }
        else
        {
            g_ParamData.cmd_ReceiveMode &= ~(1 << COM4);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com4_checker, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_hexStrictMode |= (1 << COM4);
        }
        else
        {
            g_ParamData.cmd_hexStrictMode &= ~(1 << COM4);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com6_cmd_receive, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_ReceiveMode |= (1 << COM6);
        }
        else
        {
            g_ParamData.cmd_ReceiveMode &= ~(1 << COM6);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com6_checker, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_hexStrictMode |= (1 << COM6);
        }
        else
        {
            g_ParamData.cmd_hexStrictMode &= ~(1 << COM6);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com7_cmd_receive, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_ReceiveMode |= (1 << COM7);
        }
        else
        {
            g_ParamData.cmd_ReceiveMode &= ~(1 << COM7);
        }
        if (lv_obj_has_state(guider_ui.menu_screen_sw_com7_checker, LV_STATE_CHECKED))
        {
            g_ParamData.cmd_hexStrictMode |= (1 << COM7);
        }
        else
        {
            g_ParamData.cmd_hexStrictMode &= ~(1 << COM7);
        }
        break;
    }
    default:
        break;
    }
}

static void menu_screen_btn_other_save_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
		g_ParamData.system_BeepEnableFlag = lv_obj_has_state(guider_ui.menu_screen_sw_beep_open, LV_STATE_CHECKED);
		g_ParamData.system_VoltageBeepFlag = lv_obj_has_state(guider_ui.menu_screen_sw_low_power, LV_STATE_CHECKED);
		g_ParamData.app_UseDevice = 0;
		if (lv_obj_has_state(guider_ui.menu_screen_sw_nrf24l01, LV_STATE_CHECKED))
		{
			g_ParamData.app_UseDevice |= 0x02;
		}
		if (lv_obj_has_state(guider_ui.menu_screen_sw_esp8266, LV_STATE_CHECKED))
		{
			g_ParamData.app_UseDevice |= 0x04;
		}
		if (lv_obj_has_state(guider_ui.menu_screen_sw_bluetooth, LV_STATE_CHECKED))
		{
			g_ParamData.app_UseDevice |= 0x08;
		}
		Param_Save(PARAM_SAVE_STRUCTURE_DATA);
        break;
    }
    default:
        break;
    }
}

static void menu_screen_spinbox_low_power_value_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
		g_ParamData.system_BeepVoltage = lv_spinbox_get_value(guider_ui.menu_screen_spinbox_low_power_value) / 100.0f;
        break;
		lv_slider_set_value(guider_ui.menu_screen_slider_low_power_value, (int32_t)(g_ParamData.system_BeepVoltage * 100), LV_ANIM_OFF);
    }
    default:
        break;
    }
}

static void menu_screen_slider_low_power_value_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_VALUE_CHANGED:
    {
		g_ParamData.system_BeepVoltage = lv_slider_get_value(guider_ui.menu_screen_slider_low_power_value) / 100.0f;
		lv_spinbox_set_value(guider_ui.menu_screen_spinbox_low_power_value, (int32_t)(g_ParamData.system_BeepVoltage * 100));
        break;
    }
    default:
        break;
    }
}

static void menu_screen_btn_param_ret_main_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.main_screen, guider_ui.main_screen_del, &guider_ui.menu_screen_del, setup_scr_main_screen, LV_SCR_LOAD_ANIM_OVER_BOTTOM, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void menu_screen_btn_ret_old_ui_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code)
    {
    case LV_EVENT_CLICKED:
    {
        g_ParamData.gui_useNewUI = 0;
        Param_Save(PARAM_SAVE_GUI_DATA);
        NVIC_SystemReset();
        break;
    }
    default:
        break;
    }
}

static void menu_screen_btn_system_reset_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
	case LV_EVENT_CLICKED:
	{
		NVIC_SystemReset();
		break;
	}
    default:
        break;
    }
}

void events_init_menu_screen(lv_ui *ui)
{
    lv_obj_add_event_cb(ui->menu_screen, menu_screen_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_btn_move_save, menu_screen_btn_move_save_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_kp, menu_screen_spinbox_loc_x_kp_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_ki, menu_screen_spinbox_loc_x_ki_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_kd, menu_screen_spinbox_loc_x_kd_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_output_limit, menu_screen_spinbox_loc_x_output_limit_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_x_int_limit, menu_screen_spinbox_loc_x_int_limit_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kp, menu_screen_spinbox_loc_y_kp_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_ki, menu_screen_spinbox_loc_y_ki_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_kd, menu_screen_spinbox_loc_y_kd_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_output_limit, menu_screen_spinbox_loc_y_output_limit_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_loc_y_int_limit, menu_screen_spinbox_loc_y_int_limit_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_location_K1, menu_screen_spinbox_location_K1_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_location_K2, menu_screen_spinbox_location_K2_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_location_theta, menu_screen_spinbox_location_theta_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_btn_uart_application, menu_screen_btn_uart_application_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_btn_uart_save, menu_screen_btn_uart_save_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_spinbox_low_power_value, menu_screen_spinbox_low_power_value_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_btn_other_save, menu_screen_btn_other_save_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_slider_low_power_value, menu_screen_slider_low_power_value_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_btn_param_ret_main, menu_screen_btn_param_ret_main_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->menu_screen_btn_ret_old_ui, menu_screen_btn_ret_old_ui_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui->menu_screen_btn_system_reset, menu_screen_btn_system_reset_event_handler, LV_EVENT_ALL, ui);
}

void events_init(lv_ui *ui)
{
}

extern float g_BatteryVoltage;
extern const char *s_LidarDevice[];
static const char *Car_ModeStr[] = { "停止模式", "遥控模式", "避障模式", "巡线模式" };
extern float g_FrontUltraSonicDistance, g_BackUltraSonicDistance;
extern uint8_t g_WirelessControlFlag;
extern GUI_PolarGraph_T s_polarGraph;
extern GUI_MemoryDevice_T g_LvglMapMemPainter;
extern LidarDataList_T g_LidarDataList;

void lv_update_data(lv_timer_t *timer)
{
    if (g_main_screen_loaded)
    {
        // Update main screen data
        lv_label_set_text_fmt(guider_ui.main_screen_label_battery_vol, "%.2f", g_BatteryVoltage);
        lv_label_set_text_fmt(guider_ui.main_screen_label_lidar, "%s", s_LidarDevice[g_LidarState.currentLidarType]);
        lv_label_set_text_fmt(guider_ui.main_screen_label_car_mode, "%s", Car_ModeStr[Car_GetMode()]);
        lv_label_set_text_fmt(guider_ui.main_screen_label_main_yaw, "%.2f度", g_Car.remote.carYaw);
        lv_label_set_text_fmt(guider_ui.main_screen_label_rtc, "%04d-%02d-%02d %02d:%02d:%02d", g_RTC_Data.year, g_RTC_Data.month, g_RTC_Data.day, g_RTC_Data.hour, g_RTC_Data.minute, g_RTC_Data.second);
        lv_label_set_text_fmt(guider_ui.main_screen_label_cs200a_front, "%.2fcm", g_FrontUltraSonicDistance);
        lv_label_set_text_fmt(guider_ui.main_screen_label_cs200a_back, "%.2fcm", g_BackUltraSonicDistance);
        lv_label_set_text(guider_ui.main_screen_label_remote, g_WirelessControlFlag > 0 ? "遥控器  " : "串口遥控");
        lv_label_set_text_fmt(guider_ui.main_screen_label_light_pwm, "%-3d%%", g_LightBrightness);
        lv_label_set_text_fmt(guider_ui.main_screen_label_servo1_angle, "%.2f度", g_ServoAngle[SERVO_1]);
        lv_label_set_text_fmt(guider_ui.main_screen_label_servo2_angle, "%.2f度", g_ServoAngle[SERVO_2]);
		lv_label_set_text_fmt(guider_ui.main_screen_label_pos, "X=%.2fm Y=%.2fm Yaw=%.2f度", g_IMU.LocationX, g_IMU.LocationY, g_Car.remote.carYaw);
        
        /* 添加激光雷达数据点 */
        if (g_LidarDataList.count <= PACKET_LIDAR_MAX_SAMPLES && g_LidarDataList.count > 0)
        {
            /* 清空原来的数据点 */
            GUI_PolarGraphClearPoints(&s_polarGraph);
            
            for (uint16_t i = 0; i < g_LidarDataList.count; i++)
            {
                GUI_PolarGraphAddPoint(&s_polarGraph, g_LidarDataList.buffer[i].angle + 90, g_LidarDataList.buffer[i].distance, GUI_MAGENTA);
            }
        }
        /* 绘制极坐标图 */
        GUI_PolarGraphDraw(&s_polarGraph);
        
        lv_canvas_set_buffer(guider_ui.main_screen_canvas_main_lidar, s_polarGraph.GraphBuffer, 300, 300, LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED);
        lv_canvas_set_buffer(guider_ui.main_screen_canvas_main_map, g_LvglMapMemPainter.Buffer, 300, 300, LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED);
    }

    if (g_menu_screen_loaded)
    {
        // Update menu screen data
		lv_label_set_text_fmt(guider_ui.menu_screen_label_car_location, "X=%.2fm Y=%.2fm Yaw=%.2f度", g_IMU.LocationX, g_IMU.LocationY, g_Car.remote.carYaw);
    }
    
    if (Key_IsLongPressed(KEY_ENTER))
    {
        g_ParamData.gui_useNewUI = 0;
        Param_Save(PARAM_SAVE_STRUCTURE_DATA);
        NVIC_SystemReset();
    }
}
