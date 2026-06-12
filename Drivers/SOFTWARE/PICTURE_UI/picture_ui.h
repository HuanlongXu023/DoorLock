/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-08 18:26:48
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-09 18:18:21
 * @FilePath     : \Drivers\SOFTWARE\PICTURE_UI\picture_ui.h
 * @Description  : 图片显示界面代码
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */
#ifndef _PICTURE_UI_H
#define _PICTURE_UI_H

#include "./SYSTEM/sys/sys.h"

#define PIC_DIR "0:/TEST"

extern char *picture_key_tb[4];

uint16_t pic_get_tnum(char *path);
void picture_ui_init(void);
void my_picture(void);

#endif
