/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-01 14:47:37
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-13 15:36:34
 * @FilePath     : \MDK-ARMe:\单片机project\STM32工程\智能门锁\智能门锁\User\main.c
 * @Description  : 
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */
/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-01 14:47:37
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-12 14:00:57
 * @FilePath     : User\main.c
 * @Description  : 主函数，主要用做初始化各个模块，和调用模块函数
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */


#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/NORFLASH/norflash.h"
#include "./BSP/SRAM/sram.h"
#include "./MALLOC/malloc.h"
#include "./BSP/TOUCH/touch.h"
#include "./SOFTWARE/OPEN/open.h"
//#include "./FATFS/exfuns/exfuns.h"
#include "./BSP/RC522/rc522.h"
//#include "./BSP/OV2640/ov2640.h"
#include "./BSP/MOTOR/motor.h"
#include "./BSP/RTC/rtc.h"
#include "./BSP/TPAD/tpad.h"
#include "./BSP/REMOTE/remote.h"
#include "./BSP/BEEP/beep.h"
#include "./BSP/as608/as608.h"
#include "./SOFTWARE/LVGL_UI/lvgl_ui.h"
#include "./SOFTWARE/MW822/mw822.h"
#include "lvgl.h"
#include "btim.h"
#include "stdio.h"
 
int main(void)
{
    HAL_Init();
    sys_stm32_clock_init(336, 8, 2, 7);
    delay_init(168);
    led_init();
    key_init();
    usart_init(115200);
    printf("\r\n===== System Boot =====\r\n");
    lcd_init();
    printf("[OK] lcd_init, LCD ID: 0x%04X, %dx%d\r\n", lcddev.id, lcddev.width, lcddev.height);
    norflash_init();
    printf("[OK] norflash_init\r\n");
    //sram_init();  
    printf("[OK] sram_init\r\n");
    my_mem_init(SRAMIN);
    //my_mem_init(SRAMEX);
    printf("[OK] my_mem_init (SRAMIN + SRAMEX)\r\n");
    tp_dev.init();
    //exfuns_init();
    //f_mount(fs[0], "0:", 1);
    //f_mount(fs[1], "1:", 1);
    //ov2640_init();
    rc522_init();
    open_get_password();
    rtc_init();
    tpad_init(6);
    remote_init();
    beep_init();
    motor_init();
    as608_init();

    /* AS608 握手 */
    {
        uint32_t as608_addr;
        uint8_t res = GZ_HandShake(&as608_addr);
        if (res == 0)
            printf("AS608 OK, Addr: 0x%08X\r\n", (unsigned int)as608_addr);
        else
            printf("AS608 HandShake FAILED\r\n");
    }

    /* 初始化ESP8266，连接WiFi并建立TCP透传连接 */
    mw8266_run(1);

    btim_timx_int_init(10 - 1, 8400 - 1);

    printf("[..] lv_init\r\n");
    lv_init();
    printf("[..] lv_port_disp_init\r\n");
    lv_port_disp_init();
    printf("[..] lv_port_indev_init\r\n");
    lv_port_indev_init();
    printf("[..] lvgl_ui_init\r\n");
    lvgl_ui_init();
    printf("[OK] All init done, entering main loop\r\n");

    uint8_t remote_key = 0;
    uint16_t t = 0;
    extern uint8_t open_sta;
    char time_buf[20];
    uint8_t hour, min, sec, ampm;
    uint8_t year, month, date, week;

    //rc522_test();
 
    while (1)
    {
        lv_task_handler();

        {
            uint8_t act = lvgl_ui_get_pending_action();
            if (act == 1) fingerprint_enroll();
            else if (act == 2) fingerprint_verify();
        }

        t++;
        if (t >= 500)
        {
            t = 0;
            rtc_get_time(&hour, &min, &sec, &ampm);
            rtc_get_date(&year, &month, &date, &week);
            sprintf(time_buf, "%04d-%02d-%02d %02d:%02d:%02d",
                    2000 + year, month, date,
                    hour, min, sec);
            lvgl_ui_set_time(time_buf);
        }

        if (t % 20 == 0)
        {
            remote_key = remote_scan();
            if (remote_key)
                remote_key_judge(remote_key);

            rc522_judge();
            mw8266_judge();
        }

        if (open_sta == 1)
        {
            lvgl_ui_show_door_opened();
            lv_task_handler();
            motor_angle(1,1,90,1);
            beep_once();
            open_sta = 2;
        }
        else if (open_sta == 2 && (t % 50 == 0))
        {
            if (tpad_scan(0))
            {
                clear_and_main();
            }
        }
    }
}

