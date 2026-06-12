/**
  *****************************************************************************
  * @file                ui.c
  * @brief               LED上的UI显示函数
  * @version             v1.0
  * @author              GuiYi
  * @date                2025-02-06
  *****************************************************************************
 */

#include "./SOFTWARE/KEY_UI/key_ui.h"
#include "./BSP/LCD/lcd.h"
#include "./TEXT/text.h"
 
char *kbd_tb[16]={"1","2","3","4","5","6","7","8","9","DEL","0","OK","Show","Set","Enroll","Finger"};                                  /* 按键显示的内容 */

uint16_t kbdxsize=86;                                                                                                           /* 虚拟键盘按键宽度 */
uint16_t kbdysize=43;                                                                                                           /* 虚拟键盘按键高度 */

uint16_t disxsize=43;                                                                                                           /* 密码显示界面宽度 */
uint16_t disysize=43;                                                                                                           /* 密码显示界面高度 */

uint16_t labxsize=30;                                                                                                           /* 提示文字界面宽度 */
uint16_t labysize=70;


/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  输入密码界面的初始化函数，显示初始界面
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  */
void password_ui_init(uint16_t x,uint16_t y)                                                                                    /* x,y为画的界面的起始坐标 */
{
    /* 画按键包裹的矩形 */
    lcd_draw_rectangle(x,y,x+kbdxsize*3,y+kbdysize*4,RED);                                                                      /* 调用画矩形函数 */
    lcd_draw_rectangle(x + kbdxsize, y, x + kbdxsize * 2, y + kbdysize * 4, RED);
    lcd_draw_rectangle(x, y + kbdysize, x + kbdxsize * 3, y + kbdysize * 3, RED);
    lcd_draw_rectangle(x,y,x+kbdxsize*3,y+kbdysize*2,RED);
    
    lcd_draw_rectangle(x,y+kbdysize*4,x+kbdxsize*3,y+kbdysize*5,RED);
    lcd_draw_rectangle(x,y+kbdysize*4,x+kbdxsize*3/2,y+kbdysize*5,RED);
    
    /* 显示数字和汉字 */
    for(uint16_t i=0;i<12;i++)
    {
        text_show_string_middle(x + (i % 3)*kbdxsize, y + 11 + kbdysize * (i / 3), (char *)kbd_tb[i], 16, kbdxsize, BLUE);      /* y+11为距离矩形上边缘的距离 */
    }
    
    text_show_string_middle(x,y+11+kbdysize*4,(char *)kbd_tb[12],16,kbdxsize*3/2,BLUE);                                          /* y+11为距离矩形上边缘的距离 */
    text_show_string_middle(x+kbdxsize*3/2,y+11+kbdysize*4,(char *)kbd_tb[13],16,kbdxsize*3/2,BLUE);                             /* y+11为距离矩形上边缘的距离 */

    /* 第6行：指纹按钮 */
    lcd_draw_rectangle(x, y+kbdysize*5, x+kbdxsize*3, y+kbdysize*6, RED);
    lcd_draw_rectangle(x, y+kbdysize*5, x+kbdxsize*3/2, y+kbdysize*6, RED);
    text_show_string_middle(x, y+11+kbdysize*5, (char *)kbd_tb[14], 16, kbdxsize*3/2, BLUE);
    text_show_string_middle(x+kbdxsize*3/2, y+11+kbdysize*5, (char *)kbd_tb[15], 16, kbdxsize*3/2, BLUE);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  密码显示界面初始化
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  */
void display_ui_init(uint16_t x,uint16_t y)                                                                                     /* x,y为画的界面的起始坐标 */
{
    /* 画密码显示框 */
    lcd_draw_rectangle(x,y,x+disxsize*6,y+disysize,RED);                                                                        /* 调用画矩形函数 */
    lcd_draw_rectangle(x+disxsize,y,x+disxsize*5,y+disysize,RED);
    lcd_draw_rectangle(x+disxsize*2,y,x+disxsize*4,y+disysize,RED);
    lcd_draw_rectangle(x,y,x+disxsize*3,y+disysize,RED);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  按钮状态切换ui
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  * @param  keyx: [哪一个按钮] 
  * @param  sta: [按钮状态] 
        @arg 1:[按钮按下]
        @arg 0:[按钮没按下]
  */
void key_status_ui(uint16_t x,uint16_t y,uint8_t keyx, uint8_t sta)                                                             /* keyx为按键号，sta：1为按下，0为松开 */
{
    uint16_t i = keyx / 3, j = keyx % 3;

    if(keyx==12)
    {
        if(sta)
        {
            lcd_fill(x+1, y + 4 * kbdysize + 1, x +kbdxsize*3/2-1, y + 5 * kbdysize - 1, GREEN);
        }
        else
        {
            lcd_fill(x+1, y + 4 * kbdysize + 1, x +kbdxsize*3/2-1, y + 5 * kbdysize - 1, WHITE);
        }
    }

    if(keyx==13)
    {
        if(sta)
        {
            lcd_fill(x+1+kbdxsize*3/2, y + 4 * kbdysize + 1, x +kbdxsize*3-1, y + 5 * kbdysize - 1, GREEN);
        }
        else
        {
            lcd_fill(x+1+kbdxsize*3/2, y + 4 * kbdysize + 1, x +kbdxsize*3-1, y + 5 * kbdysize - 1, WHITE);
        }
    }

    if(keyx==14)
    {
        if(sta)
            lcd_fill(x+1, y + 5*kbdysize + 1, x+kbdxsize*3/2-1, y + 6*kbdysize - 1, GREEN);
        else
            lcd_fill(x+1, y + 5*kbdysize + 1, x+kbdxsize*3/2-1, y + 6*kbdysize - 1, WHITE);
    }

    if(keyx==15)
    {
        if(sta)
            lcd_fill(x+1+kbdxsize*3/2, y + 5*kbdysize + 1, x+kbdxsize*3-1, y + 6*kbdysize - 1, GREEN);
        else
            lcd_fill(x+1+kbdxsize*3/2, y + 5*kbdysize + 1, x+kbdxsize*3-1, y + 6*kbdysize - 1, WHITE);
    }
    
    if(sta&&keyx<12)
    {
        lcd_fill(x + j * kbdxsize + 1, y + i * kbdysize + 1, x + j * kbdxsize + kbdxsize - 1, y + i * kbdysize + kbdysize - 1, GREEN);
    }
    else if(keyx<12)
    {
        lcd_fill(x + j * kbdxsize + 1, y + i * kbdysize + 1, x + j * kbdxsize + kbdxsize - 1, y + i * kbdysize + kbdysize - 1, WHITE);
    }
    
    if(keyx<12)text_show_string_middle(x + j * kbdxsize, y + 11 + kbdysize * i, (char *)kbd_tb[keyx], 16, kbdxsize, BLUE);
    else if(keyx < 14)
    {
        text_show_string_middle(x,y+11+kbdysize*4,(char *)kbd_tb[12],16,kbdxsize*3/2,BLUE);
        text_show_string_middle(x+kbdxsize*3/2,y+11+kbdysize*4,(char *)kbd_tb[13],16,kbdxsize*3/2,BLUE);
    }
    else
    {
        text_show_string_middle(x, y+11+kbdysize*5, (char *)kbd_tb[14], 16, kbdxsize*3/2, BLUE);
        text_show_string_middle(x+kbdxsize*3/2, y+11+kbdysize*5, (char *)kbd_tb[15], 16, kbdxsize*3/2, BLUE);
    }
}
/* -------------------------------- end ----------------------------------- */
 
/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  显示输入的密码
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  * @param  ord: [按钮的顺序，第几个密码] 
  * @param  num: [哪一个数字] 
  * @param  sta: [明码显示还是掩码显示] 
  *     @arg  1: [明码，显示数字]
  *     @arg  0: [掩码，显示*] 
  */
void password_show(uint16_t x,uint16_t y,uint8_t ord,uint8_t num,uint8_t sta)
{
    if(sta)
    {
        text_show_string_middle(x+(ord-1)*disxsize,11+y,kbd_tb[num-1],16,disxsize,BLUE);
    }
    else
    {
        text_show_string_middle(x+(ord-1)*disxsize,11+y,"*",16,disxsize,BLUE);
    }
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  退格按键UI实现
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  * @param  ord: [密码顺序] 
  */
void password_delete(uint16_t x,uint16_t y,uint8_t ord)
{
    lcd_fill(x+(ord-1)*disxsize+1,y+1,x+ord*disxsize-1,y+disysize-1,WHITE);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  设置密码按键按下UI
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  */
void password_reset(uint16_t x, uint16_t y)
{
    lcd_fill(30,70,200,86,WHITE);
    text_show_string(30, 70, 200, 16, "Enter Old Password", 16, 0, RED);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  清空密码显示框UI
  * @param  x: [输入的x坐标] 
  * @param  y: [输入的y坐标] 
  */
void password_clear(uint16_t x, uint16_t y)
{
    for(uint8_t i=0;i<6;i++)
    {
        password_delete(x,y,i+1);
    }
}
/* -------------------------------- end ----------------------------------- */
