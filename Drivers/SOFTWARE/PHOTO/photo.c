/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-12 10:13:18
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-12 18:58:58
 * @FilePath     : Drivers\SOFTWARE\PHOTO\photo.c
 * @Description  : 照相机显示功能，两种模式一种直接在LCD显示，一种传输到串口1
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */

#include "./SOFTWARE/PHOTO/photo.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/KEY/key.h"
#include "./BSP/OV2640/ov2640.h"
#include "./MALLOC/malloc.h"
#include "./BSP/DMA/dma.h"
#include "./BSP/RTC/rtc.h"
#include "./FATFS/exfuns/exfuns.h"
#include "string.h"

#define PIC_SAVE_DIR "0:/TEST"
#define RGB_DISPLAY_X   100
#define RGB_DISPLAY_Y   100

extern DMA_HandleTypeDef g_dma_handle; /* DMA句柄 */

/**  设置JPEG处理模式 0：保存到tf卡中
 *                   1：通过串口1发送出去                  */
#define JPEG_MODE   0
uint8_t *jpeg_buf;                     /* jpeg和dma的数据缓存 */

#if JPEG_MODE
/**
 ***************************************************************************************************
 * @description  : DMA传输数据到串口，自动发送
 * @param         {uint32_t} start  缓冲数据中图片开始位置
 * @param         {uint32_t} end    缓冲数据中图片结束位置
 * @return        {*}
 ***************************************************************************************************
 */
void jpeg_dma_usart(uint32_t start, uint32_t end)
{
    dma_init(DMA1_Channel4);

    uint32_t SEND_BUF_SIZE;

    SEND_BUF_SIZE = end - start + 1;

    HAL_UART_Transmit_DMA(&g_uart1_handle, jpeg_buf + start, SEND_BUF_SIZE);
    while (1)
    {
        if (__HAL_DMA_GET_FLAG(&g_dma_handle, DMA_FLAG_TC4)) /* 等待 DMA1_Channel4 传输完成 */
        {
            __HAL_DMA_CLEAR_FLAG(&g_dma_handle, DMA_FLAG_TC4); /* 清除 DMA1_Channel4 传输完成标志 */
            HAL_UART_DMAStop(&g_uart1_handle);                 /* 传输完成以后关闭串口DMA */
            break;
        }
    }
}
#endif

#if ~JPEG_MODE
/**
 ***************************************************************************************************
 * @description  : 把jpeg数据保存到tf卡中的TEST文件夹里，直接为图片格式
 * @param         {uint32_t} start :jpeg缓存数据头
 * @param         {uint32_t} end   :jpeg缓存数据尾部
 * @return        {*}
 ***************************************************************************************************
 */
void jpeg_save_tf(uint32_t start, uint32_t end)
{
    uint32_t SEND_BUF_SIZE;
    SEND_BUF_SIZE = end - start + 1;
    
    FIL *fil_obj;
    char str[32];
    char str1[16];
    fil_obj = mymalloc(SRAMIN, sizeof(FIL));

    uint8_t res;
    uint16_t wd_conut;

    strcpy(str, PIC_SAVE_DIR);
    sprintf(str1, "/%02d%02d%02d", calendar.year, calendar.month, calendar.date);
    strcat(str, str1);
    strcat(str, "_");
    sprintf(str1, "%02d%02d%02d", calendar.hour, calendar.min, calendar.sec);
    strcat(str, str1);
    strcat(str, ".jpeg");
    
    res = f_open(fil_obj, str, FA_READ | FA_WRITE | FA_OPEN_ALWAYS);
    if(!res)
    {
        f_write(fil_obj, jpeg_buf + start, (UINT)SEND_BUF_SIZE, (UINT *)&wd_conut);
    }
    f_close(fil_obj);
    
    myfree(SRAMIN, fil_obj);
}
#endif

/**
 ***************************************************************************************************
 * @description  : JPEG模式，把图片数据传输到串口1
 * @return        {*}
 ***************************************************************************************************
 */
void ov2640_jpeg_test(void)
{
    uint8_t flg = 0;
    //! 内存申请
    jpeg_buf = mymalloc(SRAMIN, 10 * 1024); /* 10K左右，还可以更小，具体没有测试 */
    volatile uint32_t jpeg_data_len = 0;
    /* 尝试次数 */
    uint8_t t = 10  ;
    
    /* 设置输出帧率 */
    ov2640_speed_ctrl(16, 16);
    /* 设置图像模式 */
    ov2640_jpeg_mode();
    /* 设置输出图像大小 */
    ov2640_outsize_set(160, 120);

    while (1)
    {
        if(t-- == 0)
            break;
        jpeg_data_len = 0;
        while (HAL_GPIO_ReadPin(OV2640_VSYNC_GPIO_PORT, OV2640_VSYNC_GPIO_PIN) == 0)
        {
        } /* 等待帧同步 */

        while (HAL_GPIO_ReadPin(OV2640_VSYNC_GPIO_PORT, OV2640_VSYNC_GPIO_PIN) == 1)
        {
            while (HAL_GPIO_ReadPin(OV2640_HREF_GPIO_PORT, OV2640_HREF_GPIO_PIN) == 1)
            {
                while (HAL_GPIO_ReadPin(OV2640_PCLK_GPIO_PORT, OV2640_PCLK_GPIO_PIN) == 0)
                    ;
                jpeg_buf[jpeg_data_len] = OV2640_DATA;
                if (jpeg_buf[jpeg_data_len] == 0xD9 && jpeg_buf[jpeg_data_len - 1] == 0xFF)
                {
                    goto out;
                }
                while (HAL_GPIO_ReadPin(OV2640_PCLK_GPIO_PORT, OV2640_PCLK_GPIO_PIN) == 1)
                    ;
                jpeg_data_len++;
            }
        }
    goto skip_for;
        
    out:

        for (uint32_t i = 0; i < jpeg_data_len + 1; i++)
        {
            if (jpeg_buf[i] == 0xFF && jpeg_buf[i + 1] == 0xD8)
            {
                if(JPEG_MODE == 0)
                jpeg_save_tf(i, jpeg_data_len);
                else if(JPEG_MODE == 1)
                jpeg_dma_usart(i, jpeg_data_len);
                flg = 1;
                break;
            }
        }

        if (flg)
        {
            //! 释放内存
            myfree(SRAMIN, jpeg_buf);
            break;
        }
        
    skip_for:
        while (HAL_GPIO_ReadPin(OV2640_VSYNC_GPIO_PORT, OV2640_VSYNC_GPIO_PIN) == 1)
        {
        } /* 等待帧同步 */
    }
}

/**
 ***************************************************************************************************
 * @description  : RGB模式测试，显示在LCD上
 * @return        {*}
 ***************************************************************************************************
 */
void ov2640_rgb_test(void)
{
    uint32_t i, j;
    uint32_t pixcnt = 0; // 像素统计
    uint32_t pix = 0;
    uint16_t linepix = 0;
    uint16_t linecnt = 0; // 行数统计
    uint8_t *rgb_buf;

    /* 设置输出帧率 */
    ov2640_speed_ctrl(16, 18);
    /* 设置图像模式 */
    ov2640_rgb565_mode();
    /* 设置输出图像大小 */
    ov2640_outsize_set(128, 128);

    //! 内存申请
    rgb_buf = mymalloc(SRAMIN, 128 * 128 * 2); // 32K左右
    // 等待帧信号
    while (HAL_GPIO_ReadPin(OV2640_VSYNC_GPIO_PORT, OV2640_VSYNC_GPIO_PIN) == 0)
        ; /* 等待帧同步 */
    while (linecnt < 128)
    {
        // 当处在行信号中
        while (HAL_GPIO_ReadPin(OV2640_HREF_GPIO_PORT, OV2640_HREF_GPIO_PIN) == 1)
        {
            // 等待数据
            while (HAL_GPIO_ReadPin(OV2640_PCLK_GPIO_PORT, OV2640_PCLK_GPIO_PIN) == 0)
                ;
            rgb_buf[256 * linecnt + linepix] = OV2640_DATA;
            pix++;
            linepix++;
            while (HAL_GPIO_ReadPin(OV2640_PCLK_GPIO_PORT, OV2640_PCLK_GPIO_PIN) == 1)
                ;
            while (HAL_GPIO_ReadPin(OV2640_PCLK_GPIO_PORT, OV2640_PCLK_GPIO_PIN) == 0)
                ;
            rgb_buf[256 * linecnt + linepix] = OV2640_DATA;
            pix++;
            linepix++;
            while (HAL_GPIO_ReadPin(OV2640_PCLK_GPIO_PORT, OV2640_PCLK_GPIO_PIN) == 1)
                ;
        }
        if (pix != pixcnt)
        {
            pixcnt = pix;
            linepix = 0;
            linecnt++;
        }
    }

    lcd_clear(BLACK);

    for (i = 0; i < 128; i++)
    {
        for (j = 0; j < 128; j++)
        {
            lcd_draw_point(j + RGB_DISPLAY_X, i + RGB_DISPLAY_Y, 
            (uint16_t)(rgb_buf[2 * 128 * i + 1 + 2 * j] << 8 | rgb_buf[2 * 128 * i + 2 * j]));
        }
    }
    //! 释放内存
    myfree(SRAMIN, rgb_buf);
}
 