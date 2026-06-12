#include "./BSP/RC522/rc522.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
/**
 ***************************************************************************************************
 * @description  : rc522写IC卡数据
 * @return        {*}
 ***************************************************************************************************
 */
void rc522_test(void)
{
    uint8_t buf[20]; // 存放读取数据
    uint8_t buf_to_write[16] = {0x01,0x05,0x09,0x03,0x05,0x07,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
    uint8_t status;  // 返回符
    uint32_t temp, i;
    uint8_t KEY_A[6]= {0xff,0xff,0xff,0xff,0xff,0xff};
    uint8_t KEY_B[6]= {0xff,0xff,0xff,0xff,0xff,0xff};
    /* 扇区2的区块0 */
    uint8_t addr = 0x08;
 
    status = rc522_request(PICC_REQALL, buf); // 寻卡
    if(status == MI_OK)
    {
        status = rc522_anticoll(buf);   // 防冲突
        if (status == MI_OK)
        {
            rc522_select_tag(buf);      // 选卡

            printf("ka xu lie hao: ");
            for (i = 0; i < 4; i++)
            {
                temp = buf[i];
                printf("%X", temp);
            }
            printf("\r\n");

            /* 验证秘钥 */
            status = rc522_auth_state(0x60,0x0b,KEY_A,buf);
            if(status == MI_OK)
            {
                printf("mi yao A yan zheng OK!\r\n");
            }
            else
            {
                printf("mi yao A yan zheng FAIL!\r\n");
            }

            status = rc522_auth_state(0x60,0x0b,KEY_B,buf);
            if(status == MI_OK)
            {
                printf("mi yao B yan zheng OK!\r\n");
            }
            else
            {
                printf("mi yao A yan zheng FAIL!\r\n");
            }

            /* 读卡 */
            if(status == MI_OK)
            {
                status = rc522_read(addr, buf);
                if(status == MI_OK)
                {
                    printf("shu ju:");
                    for(i = 0; i < 16; i++)
                    {
                        printf("%02x",buf[i]);
                    }
                    printf("\r\n");
                }
                else
                {
                    printf("shu ju du qu FAIL!\r\n");
                }
            }

            /* 写卡 */
            if(status == MI_OK)
            {
                printf("xie ru zhong, bu yao yi dong ka pian!\r\n");
                
                status = rc522_write(addr , buf_to_write);
                if(status == MI_OK)
                {
                    printf("xie ru cheng gong!\r\n");
                }
                else
                {
                    printf("xie ru shi bai!\r\n");
                }
            }
        }
    }
}

/**
 ***************************************************************************************************
 * @description  : 读取rc522的数据
 * @param         {uint8_t} addr：要读取的地址
 * @param         {uint8_t *} rc522_data：读到的数据
 * @return        {uint8_t}   是否读取成功
 *      @arg      0:成功
 *      @arg      1:失败
 ***************************************************************************************************
 */
void rc522_get_date(uint8_t addr, uint8_t * rc522_data)
{
    uint8_t status;  // 返回符

    uint8_t KEY_A[6]= {0xff,0xff,0xff,0xff,0xff,0xff};
    uint8_t KEY_B[6]= {0xff,0xff,0xff,0xff,0xff,0xff};

    status = rc522_request(PICC_REQALL, rc522_data); // 寻卡
    if(status != MI_OK)
    {
        return;
    }

    status = rc522_anticoll(rc522_data);   // 防冲突
    if (status != MI_OK)
    {
        printf("RC522: anticoll failed\r\n");
        return;
    }

    status = rc522_select_tag(rc522_data);      // 选卡
    if (status != MI_OK)
    {
        printf("RC522: select failed\r\n");
        return;
    }

    /* 验证秘钥 */
    status = rc522_auth_state(0x60, 0x0b, KEY_A, rc522_data);
    if (status != MI_OK)
    {
        printf("RC522: auth A failed\r\n");
        return;
    }

    status = rc522_auth_state(0x61, 0x0b, KEY_B, rc522_data);
    if (status != MI_OK)
    {
        printf("RC522: auth B failed\r\n");
        return;
    }

    /* 读卡 */
    status = rc522_read(addr, rc522_data);
    if (status != MI_OK)
    {
        printf("RC522: read failed\r\n");
        return;
    }
    printf("RC522: card read OK, SN=%02X%02X%02X%02X\r\n", rc522_data[0], rc522_data[1], rc522_data[2], rc522_data[3]);
}

/**
 ***************************************************************************************************
 * @description  : rc522 GPIO初始化
 * @return        {*}
 ***************************************************************************************************
 */
void rc522_init(void)
{
    /* IO初始化 */
    GPIO_InitTypeDef rc522_gpio_init_struct = {0};

    rc522_gpio_init_struct.Pin = RC522_SDA_PIN;
    rc522_gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;
    rc522_gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(RC522_SDA_PORT, &rc522_gpio_init_struct);

    rc522_gpio_init_struct.Pin = RC522_SCK_PIN;
    HAL_GPIO_Init(RC522_SCK_PORT, &rc522_gpio_init_struct);

    rc522_gpio_init_struct.Pin = RC522_MOSI_PIN;
    HAL_GPIO_Init(RC522_MOSI_PORT, &rc522_gpio_init_struct);

    rc522_gpio_init_struct.Pin = RC522_RST_PIN;
    HAL_GPIO_Init(RC522_RST_PORT, &rc522_gpio_init_struct);

    rc522_gpio_init_struct.Pin = RC522_MISO_PIN;
    rc522_gpio_init_struct.Mode = GPIO_MODE_INPUT;
    rc522_gpio_init_struct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(RC522_MISO_PORT, &rc522_gpio_init_struct);

    rc522_reset();
    rc522_antenna_on();
}

/**
 ***************************************************************************************************
 * @description  : 从MFRC522的某一寄存器读一个字节数据
 * @param         {uint8_t} address： 寄存器地址
 * @return        {uint8_t} :字节数据
 ***************************************************************************************************
 */
uint8_t read_rc522(uint8_t address)
{
    uint8_t i, ucAddr;
    uint8_t ucResult = 0;

    RC522_SCK(0);
    RC522_DELAY();
    RC522_SDA(0);
    RC522_DELAY();

    ucAddr = ((address << 1) & 0x7E) | 0x80;

    for (i = 8; i > 0; i--)
    {
        if (ucAddr & 0x80)
        {
            RC522_MOSI(1);
        }
        else
        {
            RC522_MOSI(0);
        }
        RC522_DELAY();
        RC522_SCK(1);
        RC522_DELAY();
        ucAddr <<= 1;
        RC522_SCK(0);
        RC522_DELAY();
    }

    for (i = 8; i > 0; i--)
    {
        RC522_SCK(1);
        RC522_DELAY();
        ucResult <<= 1;
        ucResult |= RC522_MISO;
        RC522_SCK(0);
        RC522_DELAY();
    }

    RC522_SCK(1);
    RC522_DELAY();
    RC522_SDA(1);
    RC522_DELAY();

    return ucResult;
}

/**
 ***************************************************************************************************
 * @description  : 向MFRC522的某一寄存器写一个字节数据
 * @param         {uint8_t} address ：寄存器地址
 * @param         {uint8_t} value   ：写入的值
 * @return        {*}
 ***************************************************************************************************
 */
void write_rc522(uint8_t address, uint8_t value)
{
    uint8_t i, ucAddr;

    RC522_SCK(0);
    RC522_SDA(0);
    ucAddr = ((address << 1) & 0x7E);

    for (i = 8; i > 0; i--)
    {
        if (ucAddr & 0x80)
        {
            RC522_MOSI(1);
        }
        else
        {
            RC522_MOSI(0);
        }
        RC522_DELAY();
        RC522_SCK(1);
        RC522_DELAY();
        ucAddr <<= 1;
        RC522_SCK(0);
        RC522_DELAY();
    }

    for (i = 8; i > 0; i--)
    {
        if (value & 0x80)
        {
            RC522_MOSI(1);
        }
        else
        {
            RC522_MOSI(0);
        }
        RC522_DELAY();
        RC522_SCK(1);
        RC522_DELAY();
        value <<= 1;
        RC522_SCK(0);
        RC522_DELAY();
    }

    RC522_SCK(1);
    RC522_DELAY();
    RC522_SDA(1);
    RC522_DELAY();
}

/**
 ***************************************************************************************************
 * @description  : 复位rc522
 * @return        {uint8_t} :错误码/正确码
 ***************************************************************************************************
 */
uint8_t rc522_reset(void)
{
    // uint8_t i;
    RC522_RST(1);
    delay_us(1);
    RC522_RST(0);
    delay_us(1);
    RC522_RST(1);
    delay_us(1);

    // MFRC522_RST_H;
    write_rc522(CommandReg, 0x0F); // soft reset
    while (read_rc522(CommandReg) & 0x10)
        ; // wait chip start ok

    delay_us(1);

    write_rc522(ModeReg, 0x3D); // 和Mifare卡通讯，CRC初始值0x6363
    write_rc522(TReloadRegL, 30);
    write_rc522(TReloadRegH, 0);
    write_rc522(TModeReg, 0x8D);
    write_rc522(TPrescalerReg, 0x3E);
    write_rc522(TxAutoReg, 0x40);
    return MI_OK;
}

/**
 ***************************************************************************************************
 * @description  : 置RC522寄存器位
 * @param         {uint8_t} reg ：寄存器地址
 * @param         {uint8_t} mask    ：寄存器位
 * @return        {*}
 ***************************************************************************************************
 */
void set_bit_mask(uint8_t reg, uint8_t mask)
{
    uint8_t tmp = 0x0;
    tmp = read_rc522(reg);
    write_rc522(reg, tmp | mask); // set bit mask
}

/**
 ***************************************************************************************************
 * @description  : 清RC522寄存器位
 * @param         {uint8_t} reg ：寄存器地址
 * @param         {uint8_t} mask    ：：寄存器位
 * @return        {*}
 ***************************************************************************************************
 */
void clear_bit_mask(uint8_t reg, uint8_t mask)
{
    uint8_t tmp = 0x0;
    tmp = read_rc522(reg);
    write_rc522(reg, tmp & ~mask); // clear bit mask
}

/**
 ***************************************************************************************************
 * @description  : 通过RC522和ISO14443卡通讯
 * @param         {uint8_t} Command ：RC522命令字
 * @param         {uint8_t *} pInData 通过RC522发送到卡片的数据
 * @param         {uint8_t} InLenByte 发送数据的字节长度
 * @param         {uint8_t *} pOutData 接收到的卡片返回数据
 * @param         {uint32_t *} pOutLenBit 返回数据的位长度
 * @return        {*}
 ***************************************************************************************************
 */
uint8_t rc522_to_card(uint8_t Command,
                      uint8_t *pInData,
                      uint8_t InLenByte,
                      uint8_t *pOutData,
                      uint32_t *pOutLenBit)
{
    uint8_t status = MI_ERR;
    uint8_t irqEn = 0x00;
    uint8_t waitFor = 0x00;
    uint8_t lastBits;
    uint8_t n;
    uint32_t i;

    switch (Command)
    {
    case PCD_AUTHENT:
        irqEn = 0x12;
        waitFor = 0x10;
        break;
    case PCD_TRANSCEIVE:
        irqEn = 0x77;
        waitFor = 0x30;
        break;
    default:
        break;
    }

    write_rc522(ComIEnReg, irqEn | 0x80); // PCD_TRANSCEIVE模式 无命令改变
    clear_bit_mask(ComIrqReg, 0x80);      // IRQ开漏输出
    write_rc522(CommandReg, PCD_IDLE);    // 取消当前命令
    set_bit_mask(FIFOLevelReg, 0x80);     // 清除FIFO Flash 内ErrReg  BufferOvfl标志

    for (i = 0; i < InLenByte; i++)
    {
        write_rc522(FIFODataReg, pInData[i]); // 把数据存到FIFO
    }
    write_rc522(CommandReg, Command); // 发送FIFO内容

    if (Command == PCD_TRANSCEIVE)
    {
        set_bit_mask(BitFramingReg, 0x80); // 立即停止定时器
    }

    n = read_rc522(ComIrqReg);
    i = 1500; // 根据时钟频率调整，操作M1卡最大等待时间25ms
    do
    {
        n = read_rc522(ComIrqReg);

        i--;

    } while ((i != 0) && !(n & 0x01) && !(n & waitFor));
    clear_bit_mask(BitFramingReg, 0x80);

    if (i != 0)
    {
        if (!(read_rc522(ErrorReg) & 0x1B))
        {
            status = MI_OK;
            if (n & irqEn & 0x01)
            {
                status = MI_NOTAGERR;
            }
            if (Command == PCD_TRANSCEIVE)
            {
                n = read_rc522(FIFOLevelReg);
                lastBits = read_rc522(ControlReg) & 0x07;
                if (lastBits)
                {
                    *pOutLenBit = (n - 1) * 8 + lastBits;
                }
                else
                {
                    *pOutLenBit = n * 8;
                }
                if (n == 0)
                {
                    n = 1;
                }
                if (n > MAXRLEN)
                {
                    n = MAXRLEN;
                }
                for (i = 0; i < n; i++)
                {
                    pOutData[i] = read_rc522(FIFODataReg);
                }
            }
        }
        else
        {
            status = MI_ERR;
        }
    }

    set_bit_mask(ControlReg, 0x80); // stop timer now
    write_rc522(CommandReg, PCD_IDLE);
    return status;
}

/**
 ***************************************************************************************************
 * @description  : 开启天线，每次启动或关闭天线发射之间应至少有1ms的间隔
 * @return        {*}
 ***************************************************************************************************
 */
void rc522_antenna_on(void)
{
    uint8_t i;
    i = read_rc522(TxControlReg);
    if (!(i & 0x03))
    {
        set_bit_mask(TxControlReg, 0x03);
    }
}

/**
 ***************************************************************************************************
 * @description  : 关闭天线
 * @return        {*}
 ***************************************************************************************************
 */
void rc522_antenna_off(void)
{
    clear_bit_mask(TxControlReg, 0x03);
}

/**
 ***************************************************************************************************
 * @description  : 计算CRC
 * @param         {uint8_t} *pIndata：要读数CRC的数据
 * @param         {uint8_t} len ：数据长度
 * @param         {uint8_t} *pOutData：计算的CRC结果
 * @return        {*}
 ***************************************************************************************************
 */
void calulate_crc(uint8_t *pIndata, uint8_t len, uint8_t *pOutData)
{
    uint8_t i, n;
    clear_bit_mask(DivIrqReg, 0x04);
    write_rc522(CommandReg, PCD_IDLE);
    set_bit_mask(FIFOLevelReg, 0x80);
    for (i = 0; i < len; i++)
    {
        write_rc522(FIFODataReg, *(pIndata + i));
    }
    write_rc522(CommandReg, PCD_CALCCRC);
    i = 0xFF;
    do
    {
        n = read_rc522(DivIrqReg);
        i--;
    } while ((i != 0) && !(n & 0x04));
    pOutData[0] = read_rc522(CRCResultRegL);
    pOutData[1] = read_rc522(CRCResultRegM);
}

/**
 ***************************************************************************************************
 * @description  : 命令卡片进入休眠状态
 * @return        {uint8_t}:正确码/错误码
 ***************************************************************************************************
 */
uint8_t rc522_halt(void)
{

    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];
    uint8_t status;
    ucComMF522Buf[0] = PICC_HALT;
    ucComMF522Buf[1] = 0;
    calulate_crc(ucComMF522Buf, 2, &ucComMF522Buf[2]);

    status = rc522_to_card(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);

    return status;
}
/**
 ***************************************************************************************************
 * @description  : 寻卡
 * @param         {uint8_t} req_code :寻卡方式
 *      @arg      0x52 = 寻感应区内所有符合14443A标准的卡
 *      @arg      0x26 = 寻未进入休眠状态的卡
 * @param         {uint8_t} *pTagType :卡片类型代码
 *      @arg        0x4400 = Mifare_UltraLight
 *      @arg        0x0400 = Mifare_One(S50)
 *      @arg        0x0200 = Mifare_One(S70)
 *      @arg        0x0800 = Mifare_Pro(X)
 *      @arg        0x4403 = Mifare_DESFire
 * @return        {uint8_t}:正确码/错误码
 ***************************************************************************************************
 */
uint8_t rc522_request(uint8_t req_code, uint8_t *pTagType)
{
    uint8_t status;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];

    clear_bit_mask(Status2Reg, 0x08);
    write_rc522(BitFramingReg, 0x07);
    set_bit_mask(TxControlReg, 0x03);

    ucComMF522Buf[0] = req_code;

    status = rc522_to_card(PCD_TRANSCEIVE, ucComMF522Buf, 1, ucComMF522Buf, &unLen);

    if ((status == MI_OK) && (unLen == 0x10))
    {
        *pTagType = ucComMF522Buf[0];
        *(pTagType + 1) = ucComMF522Buf[1];
    }
    else
    {
        status = MI_ERR;
    }

    return status;
}

/**
 ***************************************************************************************************
 * @description  : 防冲突检测 读取选中卡片的卡序列号
 * @param         {uint8_t} *pSnr :卡片序列号，4字节
 * @return        {uint8_t}:正确码/错误码
 ***************************************************************************************************
 */
uint8_t rc522_anticoll(uint8_t *pSnr)
{
    uint8_t status;
    uint8_t i, snr_check = 0;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];

    clear_bit_mask(Status2Reg, 0x08);
    write_rc522(BitFramingReg, 0x00);
    clear_bit_mask(CollReg, 0x80);

    ucComMF522Buf[0] = PICC_ANTICOLL1;
    ucComMF522Buf[1] = 0x20;

    status = rc522_to_card(PCD_TRANSCEIVE, ucComMF522Buf, 2, ucComMF522Buf, &unLen);

    if (status == MI_OK)
    {
        for (i = 0; i < 4; i++)
        {
            *(pSnr + i) = ucComMF522Buf[i];
            snr_check ^= ucComMF522Buf[i];
        }
        if (snr_check != ucComMF522Buf[i])
        {
            status = MI_ERR;
        }
    }

    set_bit_mask(CollReg, 0x80);
    return status;
}

/**
 ***************************************************************************************************
 * @description  : 选定卡片
 * @param         {uint8_t} *pSnr :卡片序列号，4字节
 * @return        {uint8_t}:正确码/错误码
 ***************************************************************************************************
 */
uint8_t rc522_select_tag(uint8_t *pSnr)
{
    uint8_t status;
    uint8_t i;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];

    ucComMF522Buf[0] = PICC_ANTICOLL1;
    ucComMF522Buf[1] = 0x70;
    ucComMF522Buf[6] = 0;
    for (i = 0; i < 4; i++)
    {
        ucComMF522Buf[i + 2] = *(pSnr + i);
        ucComMF522Buf[6] ^= *(pSnr + i);
    }
    calulate_crc(ucComMF522Buf, 7, &ucComMF522Buf[7]);

    clear_bit_mask(Status2Reg, 0x08);

    status = rc522_to_card(PCD_TRANSCEIVE, ucComMF522Buf, 9, ucComMF522Buf, &unLen);

    if ((status == MI_OK) && (unLen == 0x18))
    {
        status = MI_OK;
    }
    else
    {
        status = MI_ERR;
    }

    return status;
}

/**
 ***************************************************************************************************
 * @description  : 验证卡片密码
 * @param         {uint8_t} auth_mode:密码验证模式
 *      @arg 0x60 = 验证A密钥
 *      @arg 0x61 = 验证B密钥
 * @param         {uint8_t} addr:块地址
 * @param         {uint8_t} *pKey:密码
 * @param         {uint8_t} *pSnr:卡片序列号，4字节
 * @return        {uint8_t}:正确码/错误码
 ***************************************************************************************************
 */
uint8_t rc522_auth_state(uint8_t auth_mode, uint8_t addr, uint8_t *pKey, uint8_t *pSnr)
{
    uint8_t status;
    uint32_t unLen;
    uint8_t i, ucComMF522Buf[MAXRLEN];

    ucComMF522Buf[0] = auth_mode;
    ucComMF522Buf[1] = addr;
    for (i = 0; i < 6; i++)
    {
        ucComMF522Buf[i + 2] = *(pKey + i);
    }
    for (i = 0; i < 6; i++)
    {
        ucComMF522Buf[i + 8] = *(pSnr + i);
    }
    //   memcpy(&ucComMF522Buf[2], pKey, 6);
    //   memcpy(&ucComMF522Buf[8], pSnr, 4);

    status = rc522_to_card(PCD_AUTHENT, ucComMF522Buf, 12, ucComMF522Buf, &unLen);
    if ((status != MI_OK) || (!(read_rc522(Status2Reg) & 0x08)))
    {
        status = MI_ERR;
    }

    return status;
}

/**
 ***************************************************************************************************
 * @description  : 读取M1卡一块数据
 * @param         {uint8_t} addr:块地址
 * @param         {uint8_t} *pData:读出的数据，16字节
 * @return        {uint8_t}:正确码/错误码
 ***************************************************************************************************
 */
uint8_t rc522_read(uint8_t addr, uint8_t *pData)
{
    uint8_t status;
    uint32_t unLen;
    uint8_t i, ucComMF522Buf[MAXRLEN];

    ucComMF522Buf[0] = PICC_READ;
    ucComMF522Buf[1] = addr;
    calulate_crc(ucComMF522Buf, 2, &ucComMF522Buf[2]);

    status = rc522_to_card(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);
    if ((status == MI_OK) && (unLen == 0x90))
    //   {   memcpy(pData, ucComMF522Buf, 16);   }
    {
        for (i = 0; i < 16; i++)
        {
            *(pData + i) = ucComMF522Buf[i];
        }
    }
    else
    {
        status = MI_ERR;
    }

    return status;
}

/**
 ***************************************************************************************************
 * @description  : 写数据到M1卡一块
 * @param         {uint8_t} addr:块地址
 * @param         {uint8_t} *pData:写入的数据，16字节
 * @return        {uint8_t}:正确码/错误码
 ***************************************************************************************************
 */
uint8_t rc522_write(uint8_t addr, uint8_t *pData)
{
    uint8_t status;
    uint32_t unLen;
    uint8_t i, ucComMF522Buf[MAXRLEN];

    ucComMF522Buf[0] = PICC_WRITE;
    ucComMF522Buf[1] = addr;
    calulate_crc(ucComMF522Buf, 2, &ucComMF522Buf[2]);

    status = rc522_to_card(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);

    if ((status != MI_OK) || (unLen != 4) || ((ucComMF522Buf[0] & 0x0F) != 0x0A))
    {
        status = MI_ERR;
    }

    if (status == MI_OK)
    {
        // memcpy(ucComMF522Buf, pData, 16);
        for (i = 0; i < 16; i++)
        {
            ucComMF522Buf[i] = *(pData + i);
        }
        calulate_crc(ucComMF522Buf, 16, &ucComMF522Buf[16]);

        status = rc522_to_card(PCD_TRANSCEIVE, ucComMF522Buf, 18, ucComMF522Buf, &unLen);
        if ((status != MI_OK) || (unLen != 4) || ((ucComMF522Buf[0] & 0x0F) != 0x0A))
        {
            status = MI_ERR;
        }
    }

    return status;
}
