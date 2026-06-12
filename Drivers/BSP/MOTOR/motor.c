/**
  *****************************************************************************
  * @file                motor.c
  * @brief               5线4向驱动电机驱动代码
  * @version             v1.0
  * @author              GuiYi
  * @date                2025-02-06
  *****************************************************************************
 */



#include "./BSP/MOTOR/motor.h"


/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  驱动电机初始化函数
  * @param  [无] 
  */

void motor_init(void)
{
    GPIO_InitTypeDef gpio_init_struct={0};

    MOTOR_A_GPIO_CLK_ENABLE();
    MOTOR_B_GPIO_CLK_ENABLE();
    MOTOR_C_GPIO_CLK_ENABLE();
    MOTOR_D_GPIO_CLK_ENABLE();
    
    gpio_init_struct.Mode=GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pin=MOROR_A_GPIO_PIN;
    gpio_init_struct.Pull=GPIO_PULLUP;
    gpio_init_struct.Speed=GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(MOTOR_GPIO_PORT,&gpio_init_struct);
    
    gpio_init_struct.Pin=MOROR_B_GPIO_PIN;
    HAL_GPIO_Init(MOTOR_GPIO_PORT,&gpio_init_struct);
    
    gpio_init_struct.Pin=MOROR_C_GPIO_PIN;
    HAL_GPIO_Init(MOTOR_GPIO_PORT,&gpio_init_struct);
    
    gpio_init_struct.Pin=MOROR_D_GPIO_PIN;
    HAL_GPIO_Init(MOTOR_GPIO_PORT,&gpio_init_struct);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  4步单线驱动
  * @param  step: [步数] 
  * @param  dly:  [每步之间延时时间] 
  */
void motor_rhythm_4_1_4(uint8_t step,uint16_t dly)
{
    switch(step)
    {
        case 0:
            
        case 1:
            MOTOR_A(0);MOTOR_B(1);MOTOR_C(1);MOTOR_D(1);
        break;
        
        case 2:
            MOTOR_A(1);MOTOR_B(0);MOTOR_C(1);MOTOR_D(1);
        break;
        
        case 3:
            MOTOR_A(1);MOTOR_B(1);MOTOR_C(0);MOTOR_D(1);
        break;
        
        case 4:
            MOTOR_A(1);MOTOR_B(1);MOTOR_C(1);MOTOR_D(0);
        break;
    }
    delay_ms(dly);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  4步双线驱动
  * @param  step: [步数] 
  * @param  dly:  [每步之间延时时间] 
  */
void motor_rhythm_4_2_4(uint8_t step,uint16_t dly)
{
    switch(step)
    {
        case 0:
            
        case 1:
            MOTOR_A(0);MOTOR_B(1);MOTOR_C(1);MOTOR_D(0);
        break;
        
        case 2:
            MOTOR_A(0);MOTOR_B(0);MOTOR_C(1);MOTOR_D(1);
        break;
        
        case 3:
            MOTOR_A(1);MOTOR_B(0);MOTOR_C(0);MOTOR_D(1);
        break;
        
        case 4:
            MOTOR_A(1);MOTOR_B(1);MOTOR_C(0);MOTOR_D(0);
        break;
    }
    delay_ms(dly);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  8步单双驱动
  * @param  step: [步数] 
  * @param  dly:  [每步之间延时时间] 
  */
void motor_rhythm_4_1_8(uint8_t step,uint16_t dly)
{
    switch(step)
    {
        case 0:
            
        case 1:
            MOTOR_A(0);MOTOR_B(1);MOTOR_C(1);MOTOR_D(1);
        break;
        
        case 2:
            MOTOR_A(0);MOTOR_B(0);MOTOR_C(1);MOTOR_D(1);
        break;
        
        case 3:
            MOTOR_A(1);MOTOR_B(0);MOTOR_C(1);MOTOR_D(1);
        break;
        
        case 4:
            MOTOR_A(1);MOTOR_B(0);MOTOR_C(0);MOTOR_D(1);
        break;
        
        case 5:
            MOTOR_A(1);MOTOR_B(1);MOTOR_C(0);MOTOR_D(1);
        break;
        
        case 6:
            MOTOR_A(1);MOTOR_B(1);MOTOR_C(0);MOTOR_D(0);
        break;
        
        case 7:
            MOTOR_A(1);MOTOR_B(1);MOTOR_C(1);MOTOR_D(0);
        break;
        
        case 8:
            MOTOR_A(0);MOTOR_B(1);MOTOR_C(1);MOTOR_D(0);
        break;
    }
    delay_ms(dly);
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  某个方向驱动函数，只驱动一个循环的步数
  * @param  dir:  [方向] 
  *     @arg  1:  [正向]
  *     @arg  0:  [反向]
  * @param  num:  [驱动模式]
  *     @arg  1:  [8步单双模式]
  *     @arg  2:  [4步单线模式]
  *     @arg  3:  [4步双线模式]
  * @param  dly:  [每步之间延时时间]
  */
void motor_direction(uint8_t dir,uint8_t num,uint16_t dly)
{
    if(dir)
    {
        switch(num)
        {
            case 1:
                for(uint8_t i=1;i<9;i++)
                {
                    motor_rhythm_4_1_8(i,dly);
                }
            break;
                
            case 2:
                for(uint8_t i=1;i<5;i++)
                {
                    motor_rhythm_4_1_4(i,dly);
                }
            break;
                
            case 3:
                for(uint8_t i=1;i<5;i++)
                {
                    motor_rhythm_4_2_4(i,dly);
                }
            break;
                
            default:
            break;
        }
    }
    else
    {
        switch(num)
        {
            case 1:
                for(uint8_t i=8;i>0;i++)
                {
                    motor_rhythm_4_1_8(i,dly);
                }
            break;
                
            case 2:
                for(uint8_t i=4;i>0;i++)
                {
                    motor_rhythm_4_1_4(i,dly);
                }
            break;
                
            case 3:
                for(uint8_t i=4;i>0;i++)
                {
                    motor_rhythm_4_2_4(i,dly);
                }
            break;
                
            default:
            break;
        }
    }
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  某个角度加方向的驱动函数
  * @param  dir:    [方向] 
  *     @arg  1:    [正向]
  *     @arg  0:    [反向]
  * @param  num:    [驱动模式]
  *     @arg  1:    [8步单双模式]
  *     @arg  2:    [4步单线模式]
  *     @arg  3:    [4步双线模式]
  * @param  angle:  [要旋转的角度]
  * @param  dly:    [每步之间延时时间]
  */
void motor_angle(uint8_t dir,uint8_t num,uint16_t angle,uint16_t dly)
{
    for(uint16_t i=0;i<(64*angle/45);i++)
    {
        motor_direction(dir,num,dly);
    }
    motor_stop();
}
/* -------------------------------- end ----------------------------------- */

/* -------------------------------- begin  -------------------------------- */
/**
  * @brief  停止驱动电机，重置GPIO口
  * @param  [无] 
  */
void motor_stop(void)
{
    MOTOR_A(0);
    MOTOR_B(0);
    MOTOR_C(0);
    MOTOR_D(0);
}
/* -------------------------------- end ----------------------------------- */
