#ifndef __LVGL_UI_H
#define __LVGL_UI_H

#include "lvgl.h"

void lvgl_ui_init(void);
void lvgl_ui_set_status(const char *msg);
void lvgl_ui_set_status_temp(const char *msg, uint32_t ms);
void lvgl_ui_set_password_digit(uint8_t pos, char c);
void lvgl_ui_clear_password(void);
void lvgl_ui_show_door_opened(void);
void lvgl_ui_show_main(void);
void lvgl_ui_set_time(const char *time_str);
uint8_t lvgl_ui_get_pending_action(void);

#endif
