/**
  *****************************************************************************
  * @file                open.h
  * @brief               按键以及main中使用的一些函数头函数
  * @version             v1.0
  * @author              GuiYi
  * @date                2025-02-06
  *****************************************************************************
 */


#ifndef __OPEN_H
#define __OPEN_H

#include "./SYSTEM/sys/sys.h"

#define OPEN_SAVE_ADDR_BASE   60

extern uint8_t password[6];
extern uint16_t labxpos;                        /* 提示文字X */
extern uint16_t labypos;                        /* 提示文字Y */
extern uint16_t labwidth;                       /* 提示文字宽度 */
extern uint16_t labsize;                        /* 提示文字Y大小 */
extern uint16_t labheigth;                      /* 提示文字高度 */

void open_get_password(void);
void open_save_password(void);
uint8_t lcd_get_keynum(uint16_t x, uint16_t y);
void key_pres_judge(uint8_t key);
void hard_key_pres_judge(uint8_t hard_key);
void remote_key_judge(uint8_t remote_key);
void rc522_judge(void);
void mw8266_judge(void );
void clear_and_main(void);
void fingerprint_enroll(void);
void fingerprint_verify(void);

#endif
