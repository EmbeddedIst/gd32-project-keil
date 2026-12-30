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

#include "app.h"
#include "ff.h"
#include "log.h"
#include "bsp_gpio_key.h"
#include "fatfs.h"

/**
  * @brief  简单的延时函数
  * @param nCount 传入的计数值
  * @note   软件延时函数，使用不同的系统时钟，延时不一样（系统时钟300m时钟下，单位：1/300000000 s），由于函数调用等会损耗时间，只能粗略使用
  * @retval 无
  */
static void Soft_Delay(__IO uint32_t nCount) //简单的延时函数
{
    for (; nCount != 0; nCount--);
}

//MARK: - Test

/**
 * @brief  测试LED
 */
static void Test_Led() {
    App_Init();

    /* 初始化LED */
    LED_GPIO_Config();

    /* 初始化串口 */
    USART_Config();
    LOG_D("angcyo", "Test_Led");

    LOG_D("angcyo", "main1");
    LOG_I("angcyo", "main2");
    LOG_W("angcyo", "main3");
    LOG_E("angcyo", "main4");

    while (1) {
        /* 点亮LED1,关闭LED2, LED3*/
        //printf("STEP 1");
        LOG_D("angcyo", "STEP 1 开始▶️😍");
        LED_1(0);
        LED_2(1);
        LED_3(1);
        //LOG_D("angcyo", "STEP 1");
        Soft_Delay(0X8E1A300);

        /* 点亮LED1,LED2,关闭LED3 */
        //printf("STEP 2");
        LED_1(0);
        LED_2(0);
        LED_3(1);
        Soft_Delay(0X8E1A300);

        /* 点亮LED1,LED2,LED3 */
        //printf("STEP 3");
        LED_1(0);
        LED_2(0);
        LED_3(0);
        Soft_Delay(0X8E1A300);

        /* 关闭LED1,LED2,LED1_GPIO_PORTLED3 */
        //printf("STEP 4");
        LED_1(1);
        LED_2(1);
        LED_3(1);
        Soft_Delay(0X8E1A300);

        LOG_D("angcyo", "...结束😮!");
    }
}


static FIL fnew; /* 文件对象 */
static UINT fnum; /* 文件成功读写数量 */

static BYTE WriteBuffer[] = "欢迎使用野火STM32开发板 今天是个好日子，新建文件系统测试文件\r\n"; /* 写缓冲区*/

/**
 * @brief  测试Flash
 */
static void Test_Flash() {
    App_Init();
    USART_Config();
    LOG_D("angcyo", "Test_Flash");
    uint32_t flashid = 0;

    /* 按键端口初始化 */
    //KEY_GPIO_Config();

    /* LED初始化 */
    LED_GPIO_Config();

    LOG_D("angcyo", "****** 这是一个SPI FLASH 文件系统实验 ******");

    /*初始化文件系统*/
    const Result_t ret = FatFs_Init();
    if (ret.success) {
        LOG_D("angcyo", ret.message);
    } else {
        LOG_E("angcyo", ret.message);
    }
    while (1);
}

/**
 * @brief  测试按键
 */
static void Test_Key() {
    App_Init();
    USART_Config();
    LOG_D("angcyo", "Test_Key");
    /* 按键端口初始化 */
    KEY_GPIO_Config();
}

//MARK: - main

/**
  * @brief 主函数
  * @retval 无
  */
int main(void) {
    //Test_Led();
    Test_Flash();
}
