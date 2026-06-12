/**
  *****************************************************************************
  * @file                motor.h
  * @brief               驱动电机头文件
  * @version             v1.0
  * @author              GuiYi
  * @date                2025-02-06
  *****************************************************************************
 */



#ifndef _MOTOR_H
#define _MOTOR_H

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/delay/delay.h"


#define MOTOR_GPIO_PORT                   GPIOG
#define MOROR_A_GPIO_PIN                  GPIO_PIN_0
#define MOTOR_A_GPIO_CLK_ENABLE()         do{ __HAL_RCC_GPIOG_CLK_ENABLE(); }while(0)

#define MOROR_B_GPIO_PIN                  GPIO_PIN_1
#define MOTOR_B_GPIO_CLK_ENABLE()         do{ __HAL_RCC_GPIOG_CLK_ENABLE(); }while(0)

#define MOROR_C_GPIO_PIN                  GPIO_PIN_2
#define MOTOR_C_GPIO_CLK_ENABLE()         do{ __HAL_RCC_GPIOG_CLK_ENABLE(); }while(0)

#define MOROR_D_GPIO_PIN                  GPIO_PIN_3
#define MOTOR_D_GPIO_CLK_ENABLE()         do{ __HAL_RCC_GPIOG_CLK_ENABLE(); }while(0)

#define MOTOR_A(x)   do{ x ? \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_A_GPIO_PIN, GPIO_PIN_SET) : \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_A_GPIO_PIN, GPIO_PIN_RESET); \
                         }while(0)

#define MOTOR_B(x)   do{ x ? \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_B_GPIO_PIN, GPIO_PIN_SET) : \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_B_GPIO_PIN, GPIO_PIN_RESET); \
                         }while(0)

#define MOTOR_C(x)   do{ x ? \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_C_GPIO_PIN, GPIO_PIN_SET) : \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_C_GPIO_PIN, GPIO_PIN_RESET); \
                         }while(0)

#define MOTOR_D(x)   do{ x ? \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_D_GPIO_PIN, GPIO_PIN_SET) : \
                            HAL_GPIO_WritePin(MOTOR_GPIO_PORT, MOROR_D_GPIO_PIN, GPIO_PIN_RESET); \
                         }while(0)

void motor_stop(void);
void motor_angle(uint8_t dir,uint8_t num,uint16_t angle,uint16_t dly);
void motor_direction(uint8_t dir,uint8_t num,uint16_t dly);
void motor_rhythm_4_1_8(uint8_t step,uint16_t dly);
void motor_rhythm_4_2_4(uint8_t step,uint16_t dly);
void motor_rhythm_4_1_4(uint8_t step,uint16_t dly);
void motor_init(void);

#endif
