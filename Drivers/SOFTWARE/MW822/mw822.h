/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-13 11:53:13
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-13 14:46:31
 * @FilePath     : Drivers\SOFTWARE\MW822\mw822.h
 * @Description  : MW8226相关代码
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */
#ifndef __MW822_H
#define __MW822_H

#include "./SYSTEM/sys/sys.h"

/* 连接wifi的时候需要连接的wifi名字和密码 */
#define DEMO_WIFI_SSID          "Xiaomi 12S"
#define DEMO_WIFI_PWD           "13968279626qq"
/* AP模式下设置的wifi名字和密码 */
#define DEMO_SET_WIFI_SSID      "BSP_8266"
#define DEMO_SET_WIFI_PWD       "11111111"
/* 本机的tcp服务端IP和端口 */
#define DEMO_TCP_SERVER_IP      "192.168.182.133"
#define DEMO_TCP_SERVER_PORT    "8080"

void mw8266_run(uint8_t mode);

#endif
