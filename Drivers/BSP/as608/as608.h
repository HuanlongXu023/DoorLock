#ifndef __AS608_H
#define __AS608_H

#include "./SYSTEM/sys/sys.h"
#include <string.h>
/************************** AS608 USART2 引脚定义 (PA2-TX, PA3-RX) **************************/
#define AS608_UART                      USART2
#define AS608_UART_IRQn                 USART2_IRQn
#define AS608_UART_IRQHandler           USART2_IRQHandler
#define AS608_UART_CLK_ENABLE()         do{ __HAL_RCC_USART2_CLK_ENABLE(); }while(0)

#define AS608_TX_PORT                   GPIOA
#define AS608_TX_PIN                    GPIO_PIN_2
#define AS608_TX_CLK_ENABLE()           do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

#define AS608_RX_PORT                   GPIOA
#define AS608_RX_PIN                    GPIO_PIN_3
#define AS608_RX_CLK_ENABLE()           do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

/* 触摸检测引脚 */
#define AS608_TOUCH_PORT                GPIOA
#define AS608_TOUCH_PIN                 GPIO_PIN_6
#define AS608_TOUCH_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)
#define AS608_TOUCH                     HAL_GPIO_ReadPin(AS608_TOUCH_PORT, AS608_TOUCH_PIN)

/* 接收缓冲区大小 */
#define AS608_RX_BUF_SIZE               500

/************************** AS608 指令参数 **************************/
#define CharBuffer1 0x01
#define CharBuffer2 0x02

/************************** 结构体定义 **************************/
typedef struct
{
    uint16_t pageID;    /* 指纹ID */
    uint16_t mathscore; /* 匹配得分 */
} SearchResult;

typedef struct
{
    uint16_t GZ_max;    /* 指纹最大容量 */
    uint8_t  GZ_level;  /* 安全等级 */
    uint32_t GZ_addr;   /* 模块地址 */
    uint8_t  GZ_size;   /* 通讯数据包大小 */
    uint8_t  GZ_N;      /* 波特率基数N */
} SysPara;

/************************** 全局变量 **************************/
extern UART_HandleTypeDef g_as608_uart_handle;  /* AS608专用USART2句柄 */
extern uint8_t  g_as608_rx_buf[AS608_RX_BUF_SIZE];             /* AS608接收缓冲区 */
extern volatile uint16_t g_as608_rx_len;                       /* AS608接收数据长度 */

/************************** 函数声明 **************************/
void as608_init(void);                                                      /* 初始化AS608 */

uint8_t GZ_GetImage(void);                                                  /* 录入图像 */
uint8_t GZ_GenChar(uint8_t BufferID);                                       /* 生成特征 */
uint8_t GZ_Match(void);                                                     /* 精确比对两枚指纹特征 */
uint8_t GZ_Search(uint8_t BufferID, uint16_t StartPage, uint16_t PageNum, SearchResult *p);  /* 搜索指纹 */
uint8_t GZ_RegModel(void);                                                  /* 合并特征（生成模板） */
uint8_t GZ_StoreChar(uint8_t BufferID, uint16_t PageID);                    /* 储存模板 */
uint8_t GZ_DeletChar(uint16_t PageID, uint16_t N);                          /* 删除模板 */
uint8_t GZ_Empty(void);                                                     /* 清空指纹库 */
uint8_t GZ_WriteReg(uint8_t RegNum, uint8_t DATA);                          /* 写系统寄存器 */
uint8_t GZ_ReadSysPara(SysPara *p);                                         /* 读系统基本参数 */
uint8_t GZ_SetAddr(uint32_t addr);                                          /* 设置模块地址 */
uint8_t GZ_WriteNotepad(uint8_t NotePageNum, uint8_t *content);             /* 写记事本 */
uint8_t GZ_ReadNotepad(uint8_t NotePageNum, uint8_t *note);                 /* 读记事本 */
uint8_t GZ_HighSpeedSearch(uint8_t BufferID, uint16_t StartPage, uint16_t PageNum, SearchResult *p); /* 高速搜索 */
uint8_t GZ_ValidTempleteNum(uint16_t *ValidN);                              /* 读有效模板个数 */
uint8_t GZ_HandShake(uint32_t *GZ_Addr);                                    /* 与AS608模块握手 */

const char *EnsureMessage(uint8_t ensure);                                  /* 确认码错误信息翻译 */

#endif
