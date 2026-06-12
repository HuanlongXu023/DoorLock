/**
  *****************************************************************************
  * @file                ui.h
  * @brief               显示UI头文件
  * @version             v1.0
  * @author              GuiYi
  * @date                2025-02-06
  *****************************************************************************
 */

#ifndef __UI_H
#define __UI_H

#include "./SYSTEM/sys/sys.h"

#define PASSWORD_DISPLAY_X 30                                                                                                    /**< 密码框X坐标 */
#define PASSWORD_DISPLAY_Y 100                                                                                                   /**< 密码框Y坐标 */

#define INPUT_DISPLAY_X 30                                                                                                       /**< 输入按键X坐标 */                                                                                                   /* 密码框X坐标 */
#define INPUT_DISPLAY_Y 150                                                                                                      /**< 输入按键Y坐标 */

extern uint16_t kbdxsize;                                                                                                        /**< 虚拟键盘按键宽度 */
extern uint16_t kbdysize;                                                                                                        /**< 虚拟键盘按键高度 */

extern uint16_t disxsize;                                                                                                        /**< 密码显示界面宽度 */
extern uint16_t disysize;                                                                                                        /**< 密码显示界面高度 */

void password_ui_init(uint16_t x,uint16_t y);
void display_ui_init(uint16_t x,uint16_t y);
void key_status_ui(uint16_t x,uint16_t y,uint8_t keyx, uint8_t sta);
void password_show(uint16_t x,uint16_t y,uint8_t ord,uint8_t num,uint8_t sta);
void password_delete(uint16_t x,uint16_t y,uint8_t ord);
void password_clear(uint16_t x,uint16_t y);

#endif
