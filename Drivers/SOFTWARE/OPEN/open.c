/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-03 20:51:12
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-12 11:38:39
 * @FilePath     : Drivers\SOFTWARE\OPEN\open.c
 * @Description  : 用于储存main函数调用的处理函数，使得main函数不显得臃肿
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */

#include "./SOFTWARE/OPEN/open.h"
#include "./BSP/24CXX/24cxx.h"
#include "./BSP/TOUCH/touch.h"
#include "./SOFTWARE/LVGL_UI/lvgl_ui.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/MOTOR/motor.h"
#include "./BSP/RC522/rc522.h"
#include "./MALLOC/malloc.h"
#include "./BSP/ATK_MW8266D/atk_mw8266d.h"
#include "./SOFTWARE/MW822/mw822.h"
#include "./BSP/BEEP/beep.h"
#include "./BSP/as608/as608.h"
#include "lvgl.h"
#include "string.h"
#include "stdio.h"

uint8_t password[6]= {1,1,1,1,1,1};         /* 默认密码 */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  获取24c02中的密码数据
 **/
void open_get_password(void)
{
    uint8_t *p = (uint8_t *)&password;
    uint8_t is_erased = 1;
    uint8_t i;

    at24cxx_init();                                         /* 确保I2C已初始化（电容触摸屏不调用此函数） */
    at24cxx_read(OPEN_SAVE_ADDR_BASE, p, 6);                 /* 读取6字节数据 */

    printf("EEPROM read: %02X %02X %02X %02X %02X %02X\r\n", p[0], p[1], p[2], p[3], p[4], p[5]);

    /* 检测是否首次使用（EEPROM出厂为0xFF），是则写入默认密码111111 */
    for (i = 0; i < 6; i++)
    {
        if (p[i] != 0xFF)
        {
            is_erased = 0;
            break;
        }
    }
    if (is_erased)
    {
        printf("EEPROM: all 0xFF, reset to default password\r\n");
        password[0] = 1; password[1] = 1; password[2] = 1;
        password[3] = 1; password[4] = 1; password[5] = 1;
        open_save_password();
    }
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief   把密码数据保存到24c02
 **/
void open_save_password(void)
{
    uint8_t *p = (uint8_t *)&password;   /* 指向首地址 */

    /* p指向password的地址 */
    printf("EEPROM write: %02X %02X %02X %02X %02X %02X\r\n", p[0], p[1], p[2], p[3], p[4], p[5]);
    at24cxx_write(OPEN_SAVE_ADDR_BASE, p, 6);                /* 保存6个字节数据(密码) */
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  获取按键按钮号
  *         按键1到9为数字 1到9 ，按键10为 退格 ，按键11为数字 0 ，按键12为 确认
  *         按键13为"显示密码"按键，按键14为 "设置密码"按键
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  * @retval
 **/
uint8_t lcd_get_keynum(uint16_t x, uint16_t y)
{
    (void)x; (void)y;
    return 0;
}
/* -------------------------------- end ----------------------------------- */

/***************************************************************************************************/
/* 按键参数 */
uint8_t key_ord=0;  /* 标记密码顺序 */
uint8_t reset_flag=0;   /* 判断是否处于设置密码状态 */
uint8_t reset_sta=0;    /* 判断第几次按下确定按键sta=0为第一次按下，sta=1为第二次按下 ,sta=2为第三次按下*/
uint8_t password_sta=0; /* 默认的密码显示形式为0“不显示“ */
uint8_t pw[6]={0};  /* 用于判断密码匹配的 */
uint8_t pw2[6]={0}; /* 用于重新设置密码的 */
uint8_t open_sta=0; /* 开启状态 */

uint16_t labxpos=30;    /* 提示文字X */
uint16_t labypos=70;    /* 提示文字Y */
uint16_t labwidth=200;  /* 提示文字宽度 */
uint16_t labsize=16;    /* 提示文字Y大小 */
uint16_t labheigth=16;  /* 提示文字高度 */

/**
 ***************************************************************************************************
 * @description  : 触摸屏按键处理函数
 * @param         {uint8_t} key：触摸屏按键值
 * @return        {*}
 ***************************************************************************************************
 */
void key_pres_judge(uint8_t key)
{
    /* 退格按键 */
    if(key==10&&key_ord>0)
    {
        key_ord--;
        lvgl_ui_set_password_digit(key_ord, '\0');
    }

    /* 显示密码 */
    if(key==13)
    {
        password_sta=1-password_sta;
        for(uint8_t i=0;i<key_ord;i++)
        {
            char digit = (pw[i] == 11) ? '0' : ('0' + pw[i]);
            char c = password_sta ? digit : '*';
            lvgl_ui_set_password_digit(i, c);
        }
    }

    /* 设置密码 */
    if(key==14)
    {
        reset_flag=1;
        lvgl_ui_set_status("Enter Old Password");
        lvgl_ui_clear_password();
        key_ord=0;
    }

    /* 输入6位密码 */
    if(key&&key_ord<6)
    {
        if(key!=10&&key!=12&&key!=13&&key!=14&&key!=15&&key!=16)
        {
            key_ord++;
            pw[key_ord-1]=key;
            char digit = (key == 11) ? '0' : ('0' + key);
            char c = password_sta ? digit : '*';
            lvgl_ui_set_password_digit(key_ord-1, c);
        }
    }

    /* 判断是否开门 */
    if(!open_sta&&!reset_flag&&key_ord>5&&key==12)
    {
        for(uint8_t i=0;i<6;i++)
        {
            if(password[i]!=pw[i])
            {
                lvgl_ui_set_status_temp("Wrong Password", 1500);
                break;
            }

            if(i==5)
            {
                lvgl_ui_set_status("Unlocking...");
                HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_5);
                motor_angle(1,1,90,1);
                beep_once();
                lvgl_ui_set_status("Unlock OK");
                HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_5);
                open_sta=1;
            }
        }
    }

    /* 如果处于设置密码状态（reset_flag==1） */
    else if(reset_flag&&key_ord>5)
    {
        if(key == 12)
        {
            switch (reset_sta)
            {
                case 0:
                {
                    lvgl_ui_clear_password();
                    for(uint8_t i=0;i<6;i++)
                    {
                        if(password[i]!=pw[i])
                        {
                            lvgl_ui_set_status_temp("Wrong old password", 1500);
                            key_ord=0;
                            reset_flag=0;
                            break;
                        }
                        if(i==5)
                        {
                            key_ord=0;
                            reset_sta=1;
                            lvgl_ui_set_status("Enter New Password");
                        }
                    }
                }
                break;

                case 1:
                {
                    lvgl_ui_clear_password();
                    for(uint8_t i=0;i<6;i++)
                    {
                        pw2[i]=pw[i];
                        pw[i]=0;
                    }
                    lvgl_ui_set_status("Re-enter Password");
                    key_ord=0;
                    reset_sta=2;
                }
                break;

                case 2:
                {
                    lvgl_ui_clear_password();
                    for(uint8_t i=0;i<6;i++)
                    {
                        if(pw[i]!=pw2[i])
                        {
                            lvgl_ui_set_status("Passwords not match");
                            delay_ms(500);
                            for(uint8_t j=0;j<6;j++) { pw[j]=0; pw2[j]=0; }
                            lvgl_ui_set_status("Enter Password");
                            key_ord=0;
                            reset_flag=0;
                            reset_sta=0;
                            break;
                        }
                        if(i==5)
                        {
                            for(uint8_t j=0;j<6;j++) { password[j]=pw[j]; pw2[j]=0; pw[j]=0; }
                            lvgl_ui_set_status("Password Set OK");
                            delay_ms(500);
                            open_save_password();
                            lvgl_ui_set_status("Enter Password");
                            key_ord=0;
                            reset_flag=0;
                            reset_sta=0;
                        }
                    }
                }
                break;

                default:
                break;
            }
        }
    }
}

/**
 ***************************************************************************************************
 * @description  : 硬件按钮按键处理
 * @param         {uint8_t} hard_key：硬件按键值
 * @return        {*}
 ***************************************************************************************************
 */
void hard_key_pres_judge(uint8_t hard_key)
{
    (void)hard_key;
}
    
/**
 ***************************************************************************************************
 * @description  : RC522开锁处理
 * @return        {*}
 ***************************************************************************************************
 */ 
void rc522_judge(void)
{
    uint8_t *rc522_data;
    rc522_data = mymalloc(SRAMIN, 16);
    memset(rc522_data, 0, 16);
    rc522_get_date(0x08, rc522_data);

    if (rc522_data[0] == 0 && rc522_data[1] == 0 && rc522_data[2] == 0
        && rc522_data[3] == 0 && rc522_data[4] == 0 && rc522_data[5] == 0)
    {
        myfree(SRAMIN, rc522_data);
        return;
    }

    printf("RC522 card data: %d %d %d %d %d %d\r\n",
           rc522_data[0], rc522_data[1], rc522_data[2],
           rc522_data[3], rc522_data[4], rc522_data[5]);
    printf("password:        %d %d %d %d %d %d\r\n",
           password[0], password[1], password[2],
           password[3], password[4], password[5]);

    for (uint8_t i = 0; i < 6; i++)
    {
        if(rc522_data[i] != password[i])
        {
            lvgl_ui_set_status_temp("Wrong Card", 1500);
            break;
        }
        if(i == 5)
        {
            lvgl_ui_set_status("Unlocking...");
            HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_5);
            motor_angle(1,1,90,1);
            beep_once();
            HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_5);
            lvgl_ui_set_status("Unlock OK");
            open_sta = 1;
        }
    }
    myfree(SRAMIN, rc522_data);
}

/**
 ***************************************************************************************************
 * @description  : 红外信号处理
 * @param         {uint8_t} remote_key：红外信号值
 * @return        {*}
 ***************************************************************************************************
 */
void remote_key_judge(uint8_t remote_key)
{
    printf("remote_key: %d\r\n", remote_key);
    if(remote_key == 69)
    {
        lvgl_ui_set_status("Unlocking...");
        HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_5);
        motor_angle(1,1,90,1);
        beep_once();
        HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_5);
        lvgl_ui_set_status("Unlock OK");
        open_sta = 1;
    }
}

/**
 * @brief       接收连接到的设备的数据发送到串口调试助手
 * @retval      无
 */
void mw8266_judge(void)
{
    uint8_t *buf;
    char *str;
    char str2[2];

    buf = atk_mw8266d_uart_rx_get_frame();

    if(buf != NULL)
    {
        printf("RX: [%s]\r\n", buf);

        /* 检测TCP断开，自动重连 */
        if(strstr((char *)buf, "CLOSED") != NULL)
        {
            printf("TCP disconnected, reconnecting...\r\n");
            atk_mw8266d_uart_rx_restart();
            atk_mw8266d_connect_tcp_server(DEMO_TCP_SERVER_IP, DEMO_TCP_SERVER_PORT);
            atk_mw8266d_uart_rx_restart();
            return;
        }

        str = strtok((char *)buf , ":");
        str = strtok(NULL, ":");
        if(str == NULL) { atk_mw8266d_uart_rx_restart(); return; }
        printf("PWD str: [%s], pw: %d%d%d%d%d%d\r\n", str,
               password[0],password[1],password[2],password[3],password[4],password[5]);
        for(uint8_t i = 0; i < 6; i++)
        {
            sprintf(str2, "%d", password[i]);
            if(str2[0] != str[i])
            {
                printf("Mismatch at i=%d: '%c' != '%c'\r\n", i, str2[0], str[i]);
                break;
            }
            if(i == 5)
            {
                printf("Password matched! Unlocking.\r\n");
                open_sta = 1;
            }
        }
        atk_mw8266d_uart_rx_restart();
    }
}

/**
 ***************************************************************************************************
 * @description  : 清除状态，并到主界面
 * @return        {*}
 ***************************************************************************************************
 */ 
void clear_and_main(void)
{
    lvgl_ui_show_main();
    open_sta = 0;
    key_ord = 0;
}

/**
 * @brief  指纹录入
 */
void fingerprint_enroll(void)
{
    uint8_t step = 0, ensure, i = 0;
    uint16_t valid_n = 0;

    lvgl_ui_set_status("Place finger 1st");

    while (1)
    {
        lv_task_handler();
        switch (step)
        {
            case 0:
                i++;
                ensure = GZ_GetImage();
                if (ensure == 0x00)
                {
                    ensure = GZ_GenChar(CharBuffer1);
                    if (ensure == 0x00)
                    {
                        i = 0;
                        step = 1;
                        lvgl_ui_set_status("Place finger 2nd");
                    }
                }
                break;

            case 1:
                i++;
                ensure = GZ_GetImage();
                if (ensure == 0x00)
                {
                    ensure = GZ_GenChar(CharBuffer2);
                    if (ensure == 0x00) { i = 0; step = 2; }
                }
                break;

            case 2:
                ensure = GZ_Match();
                if (ensure == 0x00)
                    step = 3;
                else
                {
                    step = 0;
                    lvgl_ui_set_status("Not match, retry");
                }
                delay_ms(500);
                break;

            case 3:
                ensure = GZ_RegModel();
                if (ensure == 0x00)
                    step = 4;
                else
                {
                    step = 0;
                    lvgl_ui_set_status("Merge fail,retry");
                }
                break;

            case 4:
                GZ_ValidTempleteNum(&valid_n);
                ensure = GZ_StoreChar(CharBuffer2, valid_n);
                if (ensure == 0x00)
                {
                    lvgl_ui_set_status("Enroll OK!");
                    delay_ms(1500);
                    lvgl_ui_set_status("Enter Password");
                    return;
                }
                else
                    step = 0;
                break;
        }

        delay_ms(500);
        if (i >= 20)
        {
            lvgl_ui_set_status("Timeout, exit");
            delay_ms(1000);
            lvgl_ui_set_status("Enter Password");
            return;
        }
    }
}

/**
 * @brief  指纹验证解锁
 */
void fingerprint_verify(void)
{
    SearchResult search;
    uint8_t ensure, i = 0;

    lvgl_ui_set_status("Place finger...");

    while (i < 20)
    {
        lv_task_handler();
        i++;
        ensure = GZ_GetImage();
        if (ensure == 0x00)
        {
            ensure = GZ_GenChar(CharBuffer1);
            if (ensure == 0x00)
            {
                ensure = GZ_HighSpeedSearch(CharBuffer1, 0, 300, &search);
                if (ensure == 0x00 && search.mathscore > 50)
                {
                    lvgl_ui_set_status("Unlocking...");
                    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_5);
                    motor_angle(1, 1, 90, 1);
                    beep_once();
                    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_5);
                    lvgl_ui_set_status("Unlock OK");
                    open_sta = 1;
                    return;
                }
                else
                {
                    lvgl_ui_set_status_temp("Identify False", 1500);
                    return;
                }
            }
        }
        delay_ms(500);
    }

    lvgl_ui_set_status_temp("Timeout, exit", 1500);
}