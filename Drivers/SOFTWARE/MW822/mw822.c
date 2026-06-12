/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-13 11:52:54
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-13 14:41:40
 * @FilePath     : Drivers\SOFTWARE\MW822\mw822.c
 * @Description  : MW8266的应用层初始化和相关函数
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */
#include "./SOFTWARE/MW822/mw822.h"
#include "./BSP/ATK_MW8266D/atk_mw8266d.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"

/**
 * @brief       MW822处理函数
 * @param       mode
 *              0:作为服务端使用，mw8266作为wifi，手机可以连接到mw8266
 *              1:作为客户端使用，连接电脑的server和wifi
 * @retval      无
 */
void mw8266_run(uint8_t mode)
{
    uint8_t ret;        /* 返回状态判断 */
    char ip_buf[16];    /* 获取mw822的ip */
    
    if(mode == 0)
    {
        /* 重新开始接收新的一帧数据 */
        atk_mw8266d_uart_rx_restart();
        /* 注意如果卡死在初始化，先看看usart.c中有没有配置mw8266所在的串口的初始化代码 */
        ret = atk_mw8266d_init(115200);
        if(ret != 0)printf("mw8266 chu shi hua shi bai\r\n");
        
        ret  = atk_mw8266d_restore();                               /* 恢复出厂设置 */
        ret += atk_mw8266d_at_test();                               /* AT测试 */
        ret += atk_mw8266d_set_mode(2);                             /* AP模式 */
        ret += atk_mw8266d_sw_reset();                              /* 软件复位 */
        delay_ms(300);
        ret += atk_mw8266d_ate_config(0);                           /* 关闭回显功能 */
        ret += atk_mw8266d_set_ap(DEMO_SET_WIFI_SSID, DEMO_SET_WIFI_PWD,4,4);  /* 设置WIFI */
        ret += atk_mw8266d_sw_reset();                              /* 软件复位 */
        delay_ms(300);
        ret += atk_mw8266d_send_at_cmd("AT+CIPMUX=1","OK",1000);    /* 使能多设备连接 */
        ret += atk_mw8266d_send_at_cmd("AT+CIPSERVER=1,5050","OK",1000);/* 配置端口号和开启server */
        ret += atk_mw8266d_send_at_cmd("AT+CIPSTO=0","OK",1000);    /* 配置客户端超时时间 0为永远不超时 */
        ret += atk_mw8266d_get_ip(ip_buf);                          /* 获取IP地址 */
    
        if (ret != 0)
        {
            printf("mw she zhi WiFi shi bai\r\n");
        }
 
        /* 重新开始接收新的一帧数据 */
        atk_mw8266d_uart_rx_restart();
    }
    else if(mode == 1)
    {
        /* 重新开始接收新的一帧数据 */
        atk_mw8266d_uart_rx_restart();

        ret = atk_mw8266d_init(115200);
        if(ret != 0)printf("mw8266 chu shi hua shi bai\r\n");
        
        ret  = atk_mw8266d_restore();                               /* 恢复出厂设置 */
        ret += atk_mw8266d_at_test();                               /* AT测试 */
        ret += atk_mw8266d_set_mode(1);                             /* sta模式 */
        ret += atk_mw8266d_sw_reset();                              /* 软件复位 */
        delay_ms(300);
        ret += atk_mw8266d_ate_config(0);                           /* 关闭回显功能 */
        ret += atk_mw8266d_join_ap(DEMO_WIFI_SSID, DEMO_WIFI_PWD);  /* 连接WIFI */
        ret += atk_mw8266d_get_ip(ip_buf);                          /* 获取IP地址 */
        
        /* 连接TCP服务器 */
        ret = atk_mw8266d_connect_tcp_server(DEMO_TCP_SERVER_IP, DEMO_TCP_SERVER_PORT);
        if (ret != 0)
        {
            printf("lian jie TCP fu wu qi shi bai!\r\n");
        }
        else
        {
            printf("TCP connected!\r\n");
        }

        /* 重新开始接收新的一帧数据 */
        atk_mw8266d_uart_rx_restart();
    }
}
