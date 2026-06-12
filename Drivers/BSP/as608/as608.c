#include "./BSP/as608/as608.h"
#include "./SYSTEM/delay/delay.h"

uint32_t AS608Addr = 0xFFFFFFFF;                        /* 模块地址，默认值 */

UART_HandleTypeDef g_as608_uart_handle;                 /* AS608专用USART2句柄 */
uint8_t  g_as608_rx_buf[AS608_RX_BUF_SIZE];             /* AS608接收缓冲区 */
volatile uint16_t g_as608_rx_len;                       /* AS608接收数据长度 */

/* 发送一个字节 */
static void Com_SendData(uint8_t data)
{
    HAL_UART_Transmit(&g_as608_uart_handle, &data, 1, 50);
}

/* 发送包头 */
static void SendHead(void)
{
    Com_SendData(0xEF);
    Com_SendData(0x01);
}

/* 发送地址 */
static void SendAddr(void)
{
    Com_SendData(AS608Addr >> 24);
    Com_SendData(AS608Addr >> 16);
    Com_SendData(AS608Addr >> 8);
    Com_SendData(AS608Addr);
}

/* 发送包标识 */
static void SendFlag(uint8_t flag)
{
    Com_SendData(flag);
}

/* 发送包长度 */
static void SendLength(int length)
{
    Com_SendData(length >> 8);
    Com_SendData(length);
}

/* 发送指令码 */
static void Sendcmd(uint8_t cmd)
{
    Com_SendData(cmd);
}

/* 发送校验和 */
static void SendCheck(uint16_t check)
{
    Com_SendData(check >> 8);
    Com_SendData(check);
}

/* 判断中断接收的数据有没有应答包
   waittime: 等待时间（单位1ms）
   返回值: 数据包首地址，超时返回0 */
static uint8_t *JudgeStr(uint16_t waittime)
{
    char *data;
    uint8_t str[8];
    str[0] = 0xef; str[1] = 0x01; str[2] = AS608Addr >> 24;
    str[3] = AS608Addr >> 16; str[4] = AS608Addr >> 8;
    str[5] = AS608Addr; str[6] = 0x07; str[7] = '\0';

    while (--waittime)
    {
        delay_ms(1);
        if (g_as608_rx_len)                     /* 接收到一个数据包 */
        {
            g_as608_rx_len = 0;
            data = strstr((const char *)&g_as608_rx_buf, (const char *)str);
            if (data)
                return (uint8_t *)data;
        }
    }
    return 0;
}

/**
 * @brief   AS608 初始化函数
 * @note    初始化 USART2 (PA2-TX, PA3-RX, 57600波特率) 及触摸引脚 (PA6)
 *          使能空闲中断用于接收AS608不定长应答包
 * @retval  无
 */
void as608_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    /* 使能GPIOA时钟（PA2/PA3/PA6共用） */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* USART2 TX 引脚 (PA2) */
    gpio_init_struct.Pin = AS608_TX_PIN;
    gpio_init_struct.Mode = GPIO_MODE_AF_PP;
    gpio_init_struct.Pull = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio_init_struct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(AS608_TX_PORT, &gpio_init_struct);

    /* USART2 RX 引脚 (PA3) */
    gpio_init_struct.Pin = AS608_RX_PIN;
    gpio_init_struct.Mode = GPIO_MODE_AF_PP;
    gpio_init_struct.Pull = GPIO_NOPULL;
    gpio_init_struct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(AS608_RX_PORT, &gpio_init_struct);

    /* 触摸检测引脚 (PA6) */
    gpio_init_struct.Pin = AS608_TOUCH_PIN;
    gpio_init_struct.Mode = GPIO_MODE_INPUT;
    gpio_init_struct.Pull = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(AS608_TOUCH_PORT, &gpio_init_struct);

    /* 使能USART2时钟 */
    __HAL_RCC_USART2_CLK_ENABLE();

    /* USART2 中断优先级配置 */
    HAL_NVIC_SetPriority(AS608_UART_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(AS608_UART_IRQn);

    /* 配置 USART2: 57600-8-N-1 */
    g_as608_uart_handle.Instance = AS608_UART;
    g_as608_uart_handle.Init.BaudRate = 57600;
    g_as608_uart_handle.Init.WordLength = UART_WORDLENGTH_8B;
    g_as608_uart_handle.Init.StopBits = UART_STOPBITS_1;
    g_as608_uart_handle.Init.Parity = UART_PARITY_NONE;
    g_as608_uart_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    g_as608_uart_handle.Init.Mode = UART_MODE_TX_RX;
    HAL_UART_Init(&g_as608_uart_handle);

    /* 启动连续接收，配合空闲中断获取AS608应答包 */
    __HAL_UART_ENABLE_IT(&g_as608_uart_handle, UART_IT_IDLE);
    HAL_UART_Receive_IT(&g_as608_uart_handle, g_as608_rx_buf, AS608_RX_BUF_SIZE);
}

/**
 * @brief       USART2 中断服务函数 (AS608指纹模块专用)
 * @note        空闲中断用于检测AS608应答包结束，
 *              RXNE中断由HAL_UART_IRQHandler内部处理
 * @retval      无
 */
void AS608_UART_IRQHandler(void)
{
    uint32_t isrflags = READ_REG(g_as608_uart_handle.Instance->SR);

    /* 先让 HAL 处理 RXNE 等中断，确保所有字节入 buffer */
    HAL_UART_IRQHandler(&g_as608_uart_handle);

    /* 再检查 IDLE 标志，表示AS608应答包接收完毕 */
    if ((isrflags & UART_FLAG_IDLE) != RESET)
    {
        __HAL_UART_CLEAR_IDLEFLAG(&g_as608_uart_handle);
        g_as608_rx_len = g_as608_uart_handle.RxXferSize - g_as608_uart_handle.RxXferCount;
        HAL_UART_AbortReceive_IT(&g_as608_uart_handle);
        HAL_UART_Receive_IT(&g_as608_uart_handle, g_as608_rx_buf, AS608_RX_BUF_SIZE);
    }
}

/* 录入图像 GZ_GetImage
   功能: 探测手指，探测到后录入指纹图像存于ImageBuffer中。
   模块返回确认码 */
uint8_t GZ_GetImage(void)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x03);
    Sendcmd(0x01);
    temp = 0x01 + 0x03 + 0x01;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 生成特征 GZ_GenChar
   参数: BufferID --> CharBuffer1:0x01  CharBuffer2:0x02
   模块返回确认码 */
uint8_t GZ_GenChar(uint8_t BufferID)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x04);
    Sendcmd(0x02);
    Com_SendData(BufferID);
    temp = 0x01 + 0x04 + 0x02 + BufferID;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 精确比对两枚指纹特征 GZ_Match
   模块返回确认码 */
uint8_t GZ_Match(void)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x03);
    Sendcmd(0x03);
    temp = 0x01 + 0x03 + 0x03;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 搜索指纹 GZ_Search
   参数: BufferID, StartPage(起始页), PageNum(页数)
   模块返回确认码 + 页号 + 匹配得分 */
uint8_t GZ_Search(uint8_t BufferID, uint16_t StartPage, uint16_t PageNum, SearchResult *p)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x08);
    Sendcmd(0x04);
    Com_SendData(BufferID);
    Com_SendData(StartPage >> 8);
    Com_SendData(StartPage);
    Com_SendData(PageNum >> 8);
    Com_SendData(PageNum);
    temp = 0x01 + 0x08 + 0x04 + BufferID
         + (StartPage >> 8) + (uint8_t)StartPage
         + (PageNum >> 8) + (uint8_t)PageNum;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
    {
        ensure = data[9];
        p->pageID    = (data[10] << 8) + data[11];
        p->mathscore = (data[12] << 8) + data[13];
    }
    else
        ensure = 0xff;
    return ensure;
}

/* 合并特征（生成模板）GZ_RegModel
   模块返回确认码 */
uint8_t GZ_RegModel(void)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x03);
    Sendcmd(0x05);
    temp = 0x01 + 0x03 + 0x05;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 储存模板 GZ_StoreChar
   参数: BufferID, PageID(指纹库位置号)
   模块返回确认码 */
uint8_t GZ_StoreChar(uint8_t BufferID, uint16_t PageID)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x06);
    Sendcmd(0x06);
    Com_SendData(BufferID);
    Com_SendData(PageID >> 8);
    Com_SendData(PageID);
    temp = 0x01 + 0x06 + 0x06 + BufferID
         + (PageID >> 8) + (uint8_t)PageID;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 删除模板 GZ_DeletChar
   参数: PageID(起始模板号), N(删除个数)
   模块返回确认码 */
uint8_t GZ_DeletChar(uint16_t PageID, uint16_t N)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x07);
    Sendcmd(0x0C);
    Com_SendData(PageID >> 8);
    Com_SendData(PageID);
    Com_SendData(N >> 8);
    Com_SendData(N);
    temp = 0x01 + 0x07 + 0x0C + (PageID >> 8) + (uint8_t)PageID + (N >> 8) + (uint8_t)N;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 清空指纹库 GZ_Empty
   模块返回确认码 */
uint8_t GZ_Empty(void)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x03);
    Sendcmd(0x0D);
    temp = 0x01 + 0x03 + 0x0D;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 写系统寄存器 GZ_WriteReg
   参数: RegNum(寄存器号: 4/5/6), DATA
   模块返回确认码 */
uint8_t GZ_WriteReg(uint8_t RegNum, uint8_t DATA)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x05);
    Sendcmd(0x0E);
    Com_SendData(RegNum);
    Com_SendData(DATA);
    temp = RegNum + DATA + 0x01 + 0x05 + 0x0E;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 读系统基本参数 GZ_ReadSysPara
   模块返回确认码 + 基本参数（16bytes） */
uint8_t GZ_ReadSysPara(SysPara *p)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x03);
    Sendcmd(0x0F);
    temp = 0x01 + 0x03 + 0x0F;
    SendCheck(temp);
    data = JudgeStr(1000);
    if (data)
    {
        ensure = data[9];
        p->GZ_max   = (data[14] << 8) + data[15];
        p->GZ_level = data[17];
        p->GZ_addr  = (data[18] << 24) + (data[19] << 16) + (data[20] << 8) + data[21];
        p->GZ_size  = data[23];
        p->GZ_N     = data[25];
    }
    else
        ensure = 0xff;
    return ensure;
}

/* 设置模块地址 GZ_SetAddr
   参数: GZ_addr
   模块返回确认码 */
uint8_t GZ_SetAddr(uint32_t GZ_addr)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x07);
    Sendcmd(0x15);
    Com_SendData(GZ_addr >> 24);
    Com_SendData(GZ_addr >> 16);
    Com_SendData(GZ_addr >> 8);
    Com_SendData(GZ_addr);
    temp = 0x01 + 0x07 + 0x15
         + (uint8_t)(GZ_addr >> 24) + (uint8_t)(GZ_addr >> 16)
         + (uint8_t)(GZ_addr >> 8) + (uint8_t)GZ_addr;
    SendCheck(temp);
    AS608Addr = GZ_addr;
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    AS608Addr = GZ_addr;
    return ensure;
}

/* 写记事本 GZ_WriteNotepad
   参数: NotePageNum(0~15), Byte32(要写入的32字节数据)
   模块返回确认码 */
uint8_t GZ_WriteNotepad(uint8_t NotePageNum, uint8_t *Byte32)
{
    uint16_t temp;
    uint8_t  ensure, i;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(36);
    Sendcmd(0x18);
    Com_SendData(NotePageNum);
    for (i = 0; i < 32; i++)
    {
        Com_SendData(Byte32[i]);
        temp += Byte32[i];
    }
    temp = 0x01 + 36 + 0x18 + NotePageNum + temp;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
        ensure = data[9];
    else
        ensure = 0xff;
    return ensure;
}

/* 读记事本 GZ_ReadNotepad
   参数: NotePageNum(0~15), Byte32(读出的32字节数据)
   模块返回确认码 + 用户信息 */
uint8_t GZ_ReadNotepad(uint8_t NotePageNum, uint8_t *Byte32)
{
    uint16_t temp;
    uint8_t  ensure, i;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x04);
    Sendcmd(0x19);
    Com_SendData(NotePageNum);
    temp = 0x01 + 0x04 + 0x19 + NotePageNum;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
    {
        ensure = data[9];
        for (i = 0; i < 32; i++)
        {
            Byte32[i] = data[10 + i];
        }
    }
    else
        ensure = 0xff;
    return ensure;
}

/* 高速搜索 GZ_HighSpeedSearch
   参数: BufferID, StartPage(起始页), PageNum(页数)
   模块返回确认码 + 页号 + 匹配得分 */
uint8_t GZ_HighSpeedSearch(uint8_t BufferID, uint16_t StartPage, uint16_t PageNum, SearchResult *p)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x08);
    Sendcmd(0x1b);
    Com_SendData(BufferID);
    Com_SendData(StartPage >> 8);
    Com_SendData(StartPage);
    Com_SendData(PageNum >> 8);
    Com_SendData(PageNum);
    temp = 0x01 + 0x08 + 0x1b + BufferID
         + (StartPage >> 8) + (uint8_t)StartPage
         + (PageNum >> 8) + (uint8_t)PageNum;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
    {
        ensure = data[9];
        p->pageID    = (data[10] << 8) + data[11];
        p->mathscore = (data[12] << 8) + data[13];
    }
    else
        ensure = 0xff;
    return ensure;
}

/* 读有效模板个数 GZ_ValidTempleteNum
   模块返回确认码 + 有效模板数量 ValidN */
uint8_t GZ_ValidTempleteNum(uint16_t *ValidN)
{
    uint16_t temp;
    uint8_t  ensure;
    uint8_t  *data;
    SendHead();
    SendAddr();
    SendFlag(0x01);
    SendLength(0x03);
    Sendcmd(0x1d);
    temp = 0x01 + 0x03 + 0x1d;
    SendCheck(temp);
    data = JudgeStr(2000);
    if (data)
    {
        ensure = data[9];
        *ValidN = (data[10] << 8) + data[11];
    }
    else
        ensure = 0xff;
    return ensure;
}

/* 与AS608模块握手 GZ_HandShake
   参数: GZ_Addr(地址指针)
   返回值: 0成功, 1失败 */
uint8_t GZ_HandShake(uint32_t *GZ_Addr)
{
    SendHead();
    SendAddr();
    Com_SendData(0X01);
    Com_SendData(0X00);
    Com_SendData(0X00);
    delay_ms(200);
    if (g_as608_rx_len)
    {
        g_as608_rx_len = 0;
        if (g_as608_rx_buf[0] == 0XEF
                && g_as608_rx_buf[1] == 0X01
                && g_as608_rx_buf[6] == 0X07)
        {
            *GZ_Addr = (g_as608_rx_buf[2] << 24) + (g_as608_rx_buf[3] << 16)
                     + (g_as608_rx_buf[4] << 8) + (g_as608_rx_buf[5]);
            return 0;
        }
    }
    return 1;
}

/* 模块应答确认码错误信息翻译 */
const char *EnsureMessage(uint8_t ensure)
{
    const char *p;
    switch (ensure)
    {
case 0x00:
            p = "OK"; break;
        case 0x01:
            p = "Packet receive error"; break;
        case 0x02:
            p = "No finger on sensor"; break;
        case 0x03:
            p = "Failed to enroll fingerprint image"; break;
        case 0x04:
            p = "Fingerprint image too dry/faint - features unclear"; break;
        case 0x05:
            p = "Fingerprint image too wet/blurry - features unclear"; break;
        case 0x06:
            p = "Fingerprint image too messy - features unclear"; break;
        case 0x07:
            p = "Too few feature points in fingerprint image"; break;
        case 0x08:
            p = "Fingerprint mismatch"; break;
        case 0x09:
            p = "No matching fingerprint found"; break;
        case 0x0a:
            p = "Feature merge failed"; break;
        case 0x0b:
            p = "Address index out of fingerprint library range"; break;
        case 0x10:
            p = "Failed to delete template"; break;
        case 0x11:
            p = "Failed to clear fingerprint library"; break;
        case 0x15:
            p = "No valid image in buffer - cannot generate image"; break;
        case 0x18:
            p = "FLASH read/write error"; break;
        case 0x19:
            p = "Undefined error"; break;
        case 0x1a:
            p = "Invalid register number"; break;
        case 0x1b:
            p = "Register setting data error"; break;
        case 0x1c:
            p = "Notepad page index error"; break;
        case 0x1f:
            p = "Fingerprint library is empty"; break;
        case 0x20:
            p = "Address index error"; break;
        default:
            p = "Invalid confirmation code from module"; break;
    }
    return p;
}
