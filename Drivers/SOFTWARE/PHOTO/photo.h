/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-12 10:13:27
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-13 14:45:37
 * @FilePath     : Drivers\SOFTWARE\PHOTO\photo.h
 * @Description  : 摄像模块相关代码
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */
#ifndef __PHOTO_H
#define __PHOTO_H

#include "./SYSTEM/sys/sys.h"

void jpeg_dma_usart(uint32_t start,uint32_t end);
void ov2640_jpeg_test(void);
void ov2640_rgb_test(void);

#endif
