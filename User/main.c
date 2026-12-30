/**
  ******************************************************************************
  * @file     main.c
  * @author   embedfire
  * @version  V1.0
  * @date     2023
  * @brief    测试led
  ******************************************************************************
  * @attention
  *
  * 实验平台：野火 GDH759IMK6-GD32开发板
  * 论坛      ：http://www.firebbs.cn
  * 官网      ：https://embedfire.com/
  * 淘宝      ：https://yehuosm.tmall.com/
  *
  ******************************************************************************
  */

#include "gd32h7xx.h"
#include <stdio.h>

#include "bsp_usart.h"
#include "bsp_gpio_led.h"


void Soft_Delay(__IO uint32_t nCount);

/**
  * @brief  主函数
  * @param  无
  * @retval 无
  */
int main(void) {
    /* 初始化LED */
    LED_GPIO_Config();

    /* 初始化串口 */
    USART_Config();

    Usart_SendString(DEBUG_USARTX, "main1\n");
    Usart_SendString(DEBUG_USARTX, "main2\r");
    printf("main3\r\n");

    while (1) {
        /* 点亮LED1,关闭LED2, LED3*/
        printf("STEP 1");
        LED_1(0);
        LED_2(1);
        LED_3(1);
        Soft_Delay(0X8E1A300);

        /* 点亮LED1,LED2,关闭LED3 */
        printf("STEP 2");
        LED_1(0);
        LED_2(0);
        LED_3(1);
        Soft_Delay(0X8E1A300);


        /* 点亮LED1,LED2,LED3 */
        printf("STEP 3");
        LED_1(0);
        LED_2(0);
        LED_3(0);
        Soft_Delay(0X8E1A300);

        /* 关闭LED1,LED2,LED1_GPIO_PORTLED3 */
        printf("STEP 4");
        LED_1(1);
        LED_2(1);
        LED_3(1);
        Soft_Delay(0X8E1A300);
    }
}

/**
  * @brief  简单的延时函数
  * @param  nCount：传入的计数值
  * @note   软件延时函数，使用不同的系统时钟，延时不一样（系统时钟300m时钟下，单位：1/300000000 s），由于函数调用等会损耗时间，只能粗略使用
  * @retval 无
  */
void Soft_Delay(__IO uint32_t nCount) //简单的延时函数
{
    for (; nCount != 0; nCount--);
}

/*********************************************END OF FILE**********************/
