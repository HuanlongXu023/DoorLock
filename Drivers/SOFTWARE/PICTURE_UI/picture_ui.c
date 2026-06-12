/**
 ***************************************************************************************************
 * @Author       : guiyi 3343184030@qq.com
 * @Date         : 2025-02-08 18:26:30
 * @LastEditors  : guiyi 3343184030@qq.com
 * @LastEditTime : 2025-02-08 18:45:51
 * @FilePath     : Drivers\SOFTWARE\PICTURE_UI\picture_ui.c
 * @Description  : 图片显示界面代码
 * @License      : Copyright (c) 2025 by guiyi, All Rights Reserved. 
 ***************************************************************************************************
 */
#include "./SOFTWARE/PICTURE_UI/picture_ui.h"
#include "./FATFS/exfuns/exfuns.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/NORFLASH/norflash.h"
#include "./MALLOC/malloc.h"
#include "string.h"
#include "math.h"
#include "./PICTURE/piclib.h"
#include "./SYSTEM/delay/delay.h"
#include "./TEXT/text.h"
#include "./BSP/TOUCH/touch.h"
#include "./SYSTEM/usart/usart.h"

#define PIC_ID_HEIGHT   40  /* 每张图片名字占用的高度 */
#define PIC_ID_START_X  30  /* 图片名字显示开始位置X */
#define PIC_ID_START_Y  20  /* 图片名字显示开始位置Y */

DIR picdir;              /* 图片目录 */

char *picture_key_tb[4]={"Prev","Next","Exit","Back"};
uint8_t page_max = 10;   /* 一页最多显示的名字 */

/**
 ***************************************************************************************************
 * @description  : 获取有效图片数量函数
 * @param         {char} *path
 * @return        {*}   无
 ***************************************************************************************************
 */
uint16_t pic_get_tnum(char *path)
{
    uint8_t res;
    uint16_t rval = 0;
    DIR tdir;                                                 /* 临时目录 */
    FILINFO *tfileinfo;                                       /* 临时文件信息 */
    tfileinfo = (FILINFO *)mymalloc(SRAMIN, sizeof(FILINFO)); /* 申请内存 */
    res = f_opendir(&tdir, (const TCHAR *)path);              /* 打开目录 */

    if (res == FR_OK && tfileinfo)
    {
        while (1) /* 查询总的有效文件数 */
        {
            res = f_readdir(&tdir, tfileinfo); /* 读取目录下的一个文件 */

            if (res != FR_OK || tfileinfo->fname[0] == 0)
                break; /* 错误了/到末尾了,退出 */

            res = exfuns_file_type(tfileinfo->fname);

            if ((res & 0XF0) == 0X50) /* 取高四位,看看是不是图片文件 */
            {
                rval++; /* 有效文件数增加1 */
            }
        }
    }

    myfree(SRAMIN, tfileinfo); /* 释放内存 */
    return rval;
}

/**
 ***************************************************************************************************
 * @description  : 图片显示UI初始化
 * @return        {*}   无
 ***************************************************************************************************
 */
void picture_ui_init(void)
{
    uint8_t res = 0;

    exfuns_init();                  /* 为fatfs相关变量申请内存 */
    f_mount(fs[0], "0:", 1);        /* 挂载SD卡 */
    res = f_mount(fs[1], "1:", 1);  /* 挂载FLASH. */

    if (res == 0X0D)                /* FLASH磁盘,FAT文件系统错误,重新格式化FLASH */
    {
        res = f_mkfs("1:", 0, 0, FF_MAX_SS);        /* 格式化FLASH,1:,盘符;0,使用默认格式化参数 */

        if (res == 0)
        {
            f_setlabel((const TCHAR *)"1:ALIENTEK");/* 设置Flash磁盘的名字为：ALIENTEK */
        }

        delay_ms(1000);
    }

    res = f_opendir(&picdir, PIC_DIR);                              /* 打开图片文件夹 */
    if (res)                                                        /* 打开失败,尝试创建目录 */
    {
        res = f_mkdir(PIC_DIR);
        if (res == FR_OK)
        {
            f_opendir(&picdir, PIC_DIR);                            /* 创建成功后重新打开 */
        }
        else
        {
            while (1)                                               /* 创建也失败,报错 */
            {
                text_show_string(30, 150, 240, 16, "Image folder error!", 16, 0, RED);
                delay_ms(200);
                lcd_fill(30, 150, 240, 186, WHITE);
                delay_ms(200);
            }
        }
    }
}

/**
 ***************************************************************************************************
 * @description  : 图片界面按钮按下提示函数
 * @param         {uint16_t} x  按钮x坐标
 * @param         {uint16_t} y  按钮y坐标
 * @param         {uint8_t} key 按钮1~3
 * @param         {uint8_t} sta 按钮状态
 * @return        {*}   无
 ***************************************************************************************************
 */
void picture_key_status(uint16_t x, uint16_t y, uint8_t key, uint8_t sta)
{
    if(sta)
    {
        lcd_fill(x + 1, y + 1, x + 80 - 1, y + 40 - 1, GREEN);
    }
    else
    {
        lcd_fill(x + 1, y + 1, x + 80 - 1, y + 40 - 1, WHITE);
    }
    text_show_string_middle(x,y+11,(char *)picture_key_tb[key-1],16,80,BLUE);            /* 显示 按钮 */
}

/**
 ***************************************************************************************************
 * @description  : 图片名字界面图片点击提示
 * @param         {uint8_t} num ：图片所在位置 从0开始
 * @param         {uint8_t} sta ：图片显示状态
 * @return        {*}
 ***************************************************************************************************
 */
void picture_name_status(uint8_t num, uint8_t sta)
{
    if(sta)
    {
        lcd_draw_rectangle(PIC_ID_START_X - 1, PIC_ID_START_Y + num * PIC_ID_HEIGHT - 1, 
                            320 - PIC_ID_START_X + 1, PIC_ID_START_Y + num * PIC_ID_HEIGHT + 
                            PIC_ID_HEIGHT + 1, GREEN);
    }
    else
    {
        lcd_draw_rectangle(PIC_ID_START_X - 1, PIC_ID_START_Y + num * PIC_ID_HEIGHT - 1, 
                            320 - PIC_ID_START_X + 1, PIC_ID_START_Y + num * PIC_ID_HEIGHT + 
                            PIC_ID_HEIGHT + 1, WHITE);
    }
}
/**
 ***************************************************************************************************
 * @description  : 图片界面按键扫描并且触发按钮变化,图片为图片序号+10；
 * @param         {uint8_t} sta 表示目前所在的界面类型
 *      @arg           0：图片列表界面
 *      @arg           1：图片显示界面
 * @return        {uint8_t} 返回按键值 图片为图片序号+10
 ***************************************************************************************************
 */
uint8_t picture_get_keynum(uint8_t sta)
{
    static uint8_t key_x=0; 
    uint8_t key=0;
    uint8_t i;

    tp_dev.scan(0);                 /* 触摸屏扫描 */

    if (tp_dev.sta & TP_PRES_DOWN)  /* 触摸屏被按下 */
    {
        for(i=0;i<3;i++)
        {
            if (tp_dev.x[0] < (30+80*i+80) &&
                tp_dev.x[0] > (30+80*i) &&
                tp_dev.y[0] < (470) &&
                tp_dev.y[0] > (430))
            {
                key = i+1;
                break;
            }
        }

        if(sta == 0)
        {
            for(i=0;i<page_max;i++)
            {
                if (tp_dev.x[0] < (320) &&
                    tp_dev.x[0] > (PIC_ID_START_X) &&
                    tp_dev.y[0] < (i*PIC_ID_HEIGHT + PIC_ID_HEIGHT + PIC_ID_START_Y) &&
                    tp_dev.y[0] > (i*PIC_ID_HEIGHT + PIC_ID_START_Y))
                {
                    key = i+11;
                    break;
                }
            }
        }

        if(sta == 1 && key == 1)
        {
            key=key+3;
        }

        if (key)
        {
            if(key == 4)
            {
                key_x = key;
            }
            else if(key < 4)
            {
                key_x = key;
                picture_key_status(30+(key-1)*80, 430, key, 1);
            }
            else if(key > 4)
            {
                key_x = key;
                picture_name_status(key - 11, 1);
            }
        }
    }
    else if (key_x)
    {
        if(key_x < 4)
        {
            picture_key_status(30+(key_x-1)*80, 430, key_x, 0);
        }
        else if(key_x > 4)
        {
            picture_name_status(key - 11, 0);
        }
        key_x = 0;
    }
    return key;
}


/**
 ***************************************************************************************************
 * @description  : 图片列表显示界面的按键UI显示
 * @return        {*}
 ***************************************************************************************************
 */
void picture_list_key_ui(void)
{
    lcd_fill(0, 430, 320, 480, WHITE);     /* 清除按钮部分显示 */

    lcd_draw_rectangle(30,430,30+80*3,430+40,RED);
    lcd_draw_rectangle(30,430,30+80*2,430+40,RED);
    lcd_draw_rectangle(30,430,30+80*1,430+40,RED);

    text_show_string_middle(30,430+11,(char *)picture_key_tb[0],16,80,BLUE);            /* 显示 上一页 */
    text_show_string_middle(30+80,430+11,(char *)picture_key_tb[1],16,80,BLUE);         /* 显示 下一页 */
    text_show_string_middle(30+80*2,430+11,( char *)picture_key_tb[2],16,80,BLUE);       /* 显示 退出 */
}

/**
 ***************************************************************************************************
 * @description  : 图片显示界面按钮UI显示
 * @return        {*}
 ***************************************************************************************************
 */
void picture_show_key_ui(void)
{

    lcd_draw_rectangle(30,430,30+80,430+40,RED);

    text_show_string_middle(30,430+11,(char *)picture_key_tb[3],16,80,BLUE);            /* 显示 返回 */
}

/**
 ***************************************************************************************************
 * @description  : 图片展示主函数
 * @return        {*}   无
 ***************************************************************************************************
 */ 
void my_picture(void)
{
    uint8_t page = 1;       /* 显示当前页数 */
    uint8_t key;            /* 获取触摸屏幕按键值 */
    char str[50];           /* 获取目录 */
    char * p;               /* 分隔字符串用的变量 */
    uint8_t res = 0;        /* 获取标志 */
    uint16_t temp;          /* 临时变量 */
    uint16_t curindex;      /* 图片当前索引 */
    uint8_t key_sta = 0;    /* 当前所属UI类型0：按键1：图片 */   
    uint8_t pic_index;      /* 索引 */
    uint16_t totpicnum;     /* 图片总数 */
    static uint8_t key_pres = 0;    /* 用于按键松开生效 */
    
    uint32_t *picoffsettbl; /* 图片文件offset索引表 */
    char * pname;           /* 带路径的文件名 */
    char * pname_mir;       /* 带路径镜像的文件名 */
    FILINFO *picfileinfo;   /* 文件信息 */

    totpicnum = pic_get_tnum(PIC_DIR);                          /* 得到总有效文件数 */

    lcd_clear(WHITE);   /* 清除显示 */

    picture_list_key_ui();          /* 显示列表显示界面按键UI */

    //! 内存申请
    pname = mymalloc(SRAMIN, 44 * totpicnum);                   /* 为图片名称字符串申请内存 */
    pname_mir = mymalloc(SRAMIN, 44 * totpicnum);               /* 为图片名称字符串镜像申请内存 */
    picfileinfo = (FILINFO *)mymalloc(SRAMIN, sizeof(FILINFO)); /* 申请内存 */
    picoffsettbl = mymalloc(SRAMIN, 4 * totpicnum);             /* 申请4*totpicnum个字节的内存,用于存放图片索引 */

    strcpy(pname,"");

    while (!picfileinfo || !picoffsettbl) /* 内存分配出错 */
    {
        text_show_string(30, 150, 240, 16, "Memory alloc fail!", 16, 0, RED);
        delay_ms(200);
        lcd_fill(30, 150, 240, 186, WHITE); /* 清除显示 */
        delay_ms(200);
    }

    /* 记录索引 */
    res = f_opendir(&picdir, PIC_DIR); /* 打开目录 */

    if (res == FR_OK)
    {
        curindex = 0; /* 当前索引为0 */

        while (1) /* 全部查询一遍 */
        {
            temp = picdir.dptr;                    /* 记录当前dptr偏移 */
            res = f_readdir(&picdir, picfileinfo); /* 读取目录下的一个文件 */

            if (res != FR_OK || picfileinfo->fname[0] == 0)
                break; /* 错误了/到末尾了,退出 */

            res = exfuns_file_type(picfileinfo->fname);

            if ((res & 0XF0) == 0X50) /* 取高四位,看看是不是图片文件 */
            {
                picoffsettbl[curindex] = temp; /* 记录索引 */
                strcat(pname, (const char *)picfileinfo->fname);/* 把文件的名字拼接到pname中！分隔 */
                strcat(pname, (const char *)"!"); 
                curindex++;
            }
        }
    }
    strcpy(pname_mir,pname);
    p = strtok(pname_mir,"!");             /* 截取用!分割的字符，即文件名字 */

    lcd_fill(0, 0, 320, 400, WHITE); /* 清除显示 */

    for (uint8_t i = 0; i < totpicnum; i++)
    {
        if((i / page_max >= page - 1) && i % page_max < page_max-1)
        {   
            /* 在LCD显示文件名字 */
            text_show_string(PIC_ID_START_X, i%page_max*PIC_ID_HEIGHT + PIC_ID_START_Y, 
                            320, 20, p, 16, 0, RED); 
        }
        else if((i / page_max >= page - 1) && i % page_max >= page_max-1)
        {
            text_show_string(PIC_ID_START_X, i%page_max*PIC_ID_HEIGHT + PIC_ID_START_Y, 
                            320, 20, p, 16, 0, RED);
            break;
        }
        p = strtok(NULL, "!");
    }

    while (1)
    {
        key = picture_get_keynum(key_sta);      /* 获取触摸屏按键 */
        if(key)
        {
            key_pres = key;
            continue;
        }
        
        temp = page;                            /* 保存当前页码 */

        switch (key_pres)
        {
            /* 显示前一页 */
        case 1:
            key_pres = 0;
            if(page > 1)
            {
                page--;
            }
            break;

            /* 显示后一页 */
        case 2:
            key_pres = 0;
            page++;
            break;

            /* 退出 */
        case 3:
            key_pres = 0;
            lcd_clear(WHITE);
            text_show_string(30, 70, 200, 16, "Enter Password", 16, 0, RED);

            //! 内存释放
            myfree(SRAMIN,pname);
            myfree(SRAMIN,pname_mir);
            myfree(SRAMIN,picfileinfo);
            myfree(SRAMIN,picoffsettbl);
            return;

            /* 返回 */
        case 4:
            key_pres = 0;
            key_sta = 0;
            picture_list_key_ui();
            goto reload_ui;

        default:
            break;
        }

            /* 选择图片 */
        if(key_pres > 10)
        {
            pic_index = key_pres-11+(page-1)*page_max;                   /* 获取索引 */

            piclib_init();                                          /* 初始化画图 */
            res = f_opendir(&picdir, (const TCHAR *)PIC_DIR);       /* 打开目录 */
            dir_sdi(&picdir, picoffsettbl[pic_index]);              /* 改变当前目录索引 */
            res = f_readdir(&picdir, picfileinfo);                  /* 读取目录下的一个文件 */

            if (res != FR_OK || picfileinfo->fname[0] == 0)
            {
                printf("error");
            }

            strcpy(pname_mir,pname);

            p = strtok(pname_mir,"!");

            for (uint8_t i = 0; i < pic_index; i++)
            {
                p = strtok(NULL,"!");
            }
            
            strcpy(str, PIC_DIR);
            strcat(str, "/");
            strcat(str, (const char *)p);    /* 将文件名接在后面 */

            lcd_clear(BLACK);       /* 清屏 */

            piclib_ai_load_picfile(str, 0, 0, lcddev.width, lcddev.height, 1); /* 显示图片 */ 

            picture_show_key_ui();  /* 显示图片显示界面按钮UI */
            key_sta = 1;
            key_pres = 0;
        }
        
            /* 当有换页按键被按下导致page改变 */
        if(page != temp)
        {   
            reload_ui:  /* GOTO 标记 */
            
            lcd_fill(0, 0, 320, 430 - 1, WHITE);
            
            strcpy(pname_mir,pname);
            p = strtok(pname_mir,"!");

            for (uint8_t i = 0; i < totpicnum; i++)
            {
                if((i / page_max >= page - 1) && i % page_max < page_max-1)
                {
                    text_show_string(PIC_ID_START_X, i%page_max*PIC_ID_HEIGHT + PIC_ID_START_Y, 
                                    320, 20, p, 16, 0, RED);
                }
                else if((i / page_max >= page - 1) && i % page_max >= page_max-1)
                {
                    text_show_string(PIC_ID_START_X, i%page_max*PIC_ID_HEIGHT + PIC_ID_START_Y, 
                                    320, 20, p, 16, 0, RED);
                    break;
                }
                p = strtok(NULL, "!");
            }
        }
    }
}

