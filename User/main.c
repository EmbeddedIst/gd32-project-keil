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
#include <string.h>

#include "bsp_gpio_led.h"

#include "app.h"
#include "ff.h"
#include "log.h"
#include "bsp_gpio_key.h"
#include "bsp_sdio_sdcard.h"
#include "key_api.h"
#include "fatfs_api.h"
#include "util_api.h"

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
static void Test_Led(void) {
    app_init(true, true, true, false);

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


typedef struct {
    uint32_t port;
    uint16_t pin;
} pin_t;

static pin_t k1 = {.port = KEY1_GPIO_PORT, .pin = KEY1_GPIO_PIN};
static pin_t k2 = {.port = KEY2_GPIO_PORT, .pin = KEY2_GPIO_PIN};

static bool pin_read(const void *hw) {
    const pin_t *p = hw;
    return is_key_down(p->port, p->pin);
}

static void on_key(const uint8_t id, const key_event_t ev, const uint8_t clicks, const void *user) {
    //(void) id;
    //(void) user;
    if (ev == KEY_EV_PRESS) {
        /* 按下处理 */
        LOG_D("angcyo", FMT("按键[%d]按下", id));
    } else if (ev == KEY_EV_RELEASE) {
        /* 抬起处理 */
        LOG_D("angcyo", FMT("按键[%d]抬起", id));
    } else if (ev == KEY_EV_LONG) {
        /* 长按处理 */
        LOG_D("angcyo", FMT("按键[%d]长按", id));
    } else if (ev == KEY_EV_CLICK) {
        /* 短按处理 */
        LOG_D("angcyo", FMT("按键[%d]短按, clicks:%d", id, clicks));
    }
}

/**
 * @brief  测试按键
 */
static void Test_Key(void) {
    app_init(true, true, true, true);
    LOG_D("angcyo", "Test_Key");
    __disable_irq();
    key_register(pin_read, &k1, true, on_key, NULL);
    key_register(pin_read, &k2, true, on_key, NULL);
    __enable_irq();

    // 主循环
    while (1) {
        //key_scan();
        key_dispatch(); // 回调在这里执行
        //other_tasks();
    }
}

/**
 * ```c
 * #define ATA_BOOT_PATH                           "0:"  //Map MMC/SD card BOOT PATH
 * #define SPI_FLASH_BOOT_PATH                     "1:"  //Map SPI FLASH BOOT PATH
 * #define INTERNAL_FLASH_BOOT_PATH                "2:"  //Map MCU INTERNAL BOOT PATH
 * ```
 */
static const TCHAR *flash_mount = FF_T("0:");

static void on_flash_key1(const uint8_t id, const key_event_t ev, const uint8_t clicks, const void *user) {
    //(void) id;
    //(void) user;
    const TCHAR *path = FF_T("/");
    if (ev == KEY_EV_PRESS) {
        /* 按下处理 */
        LOG_D("angcyo", FMT("按键[%d]按下", id));
    } else if (ev == KEY_EV_RELEASE) {
        /* 抬起处理 */
        //LOG_D("angcyo", FMT("按键[%d]抬起", id));
        uint64_t total, used;
        fatFs_get_space(flash_mount, &total, &used); // 实际使用时先判断返回的 result_t

        LOG_I("angcyo", FMT("总 %lu KB, 已用 %lu KB, 剩余 %lu KB",
                  (unsigned long) (total / 1024),
                  (unsigned long) (used / 1024),
                  (unsigned long) ((total - used) / 1024)));
    } else if (ev == KEY_EV_LONG) {
        /* 长按处理 */
        //LOG_D("angcyo", FMT("按键[%d]长按", id));
        LOG_D("angcyo", FMT("清空文件夹"));
        const result_t ret = dir_delete(flash_mount, path);
        LOG_I("angcyo", ret.message);
    } else if (ev == KEY_EV_CLICK) {
        /* 短按处理 */
        LOG_D("angcyo", FMT("文件列表"));
        static path_list_t list;
        //const result_t ret = file_list(flash_mount, "/a", &list);
        const result_t ret = file_list(flash_mount, path, true, &list);
        LOG_I("angcyo", ret.message);
        //遍历列表
        for (int i = 0; i < list.count; i++) {
            LOG_D("angcyo", FMT("%s %s -> %s",
                      list.is_dir[i] ? "[DIR] " : "[FILE]",
                      list.paths[i],
                      u16_str_after(list.paths[i], ':')
                  )
            );
        }
    }
}

static void on_flash_key2(const uint8_t id, const key_event_t ev, const uint8_t clicks, const void *user) {
    //(void) id;
    //(void) user;
    const TCHAR *path = FF_FMT("/a/a中%d.txt", clicks+1);
    if (ev == KEY_EV_PRESS) {
        /* 按下处理 */
        //LOG_D("angcyo", FMT("按键[%d]按下", id));
        LOG_D("angcyo", FMT("创建文件"));
        //dir_create(flash_mount, "/a/b/c");
        //const result_t ret = file_create(flash_mount, "/a/b/b文👿.txt", NULL, 0);
        dir_create(flash_mount, FF_T("/a"));
        //const result_t ret = file_create(flash_mount, FMT("/a/a文👿.%d.txt", clicks), NULL, 0);
        const result_t ret = file_create(flash_mount, path, NULL, 0);
        LOG_I("angcyo", ret.message);
    } else if (ev == KEY_EV_RELEASE) {
        /* 抬起处理 */
        //LOG_D("angcyo", FMT("按键[%d]抬起", id));
        LOG_D("angcyo", FMT("读取文件"));
        static BYTE buf[1024];
        UINT len = 0;
        const result_t ret = file_read(flash_mount, path, 0, buf, sizeof(buf) - 1, &len);
        // 按您 result_t 的方式检查 r；读取失败时不要使用 buf
        buf[len] = '\0'; // file_read 不会自动补
        LOG_I("angcyo", FMT("%s 读到 %u 字节↓\r\n%s", ret.message, len, buf));
    } else if (ev == KEY_EV_LONG) {
        /* 长按处理 */
        //LOG_D("angcyo", FMT("按键[%d]长按", id));
        LOG_D("angcyo", FMT("删除文件"));
        const result_t ret = file_delete(flash_mount, path);
        LOG_I("angcyo", ret.message);
    } else if (ev == KEY_EV_CLICK) {
        /* 短按处理 */
        LOG_D("angcyo", FMT("写入文件"));
        const TCHAR *path2 = FF_FMT("/a/a中%d.txt", clicks);
        const TCHAR *data = FF_FMT("Hello Clicks 文👿 : %d", clicks);
        const result_t ret = file_write(flash_mount, path2, data, u16_strlen(data), true);
        LOG_I("angcyo", ret.message);
    }
}


/**
 * @brief  测试Flash
 */
static void Test_Flash(void) {
    app_init(true, true, true, true);
    LOG_D("angcyo", "Test_Flash");

    LOG_D("angcyo", "****** 这是一个SPI FLASH 文件系统实验 ******");

    /*初始化文件系统*/
    const result_t ret = fatFs_init(flash_mount, true);
    if (ret.success) {
        LOG_D("angcyo", ret.message);
    } else {
        LOG_E("angcyo", ret.message);
    }
    __disable_irq();
    key_register(pin_read, &k1, true, on_flash_key1, NULL);
    key_register(pin_read, &k2, true, on_flash_key2, NULL);
    __enable_irq();

    // 主循环
    while (1) {
        key_dispatch(); // 回调在这里执行
        //other_tasks();
    }
}

/**
 * @brief  测试SD
 */
static void Test_SD(void) {
    app_init(true, true, true, true);
    LOG_D("angcyo", "Test_SD");

    LOG_D("angcyo", "欢迎使用野火教程——sdio sd卡测试实验（文件系统）!");

    //card_info_get();

    /*初始化文件系统*/
    const result_t ret = fatFs_init(flash_mount, true);
    if (ret.success) {
        LOG_D("angcyo", ret.message);
    } else {
        LOG_E("angcyo", ret.message);
    }
    __disable_irq();
    key_register(pin_read, &k1, true, on_flash_key1, NULL);
    key_register(pin_read, &k2, true, on_flash_key2, NULL);
    __enable_irq();

    // 主循环
    while (1) {
        key_dispatch(); // 回调在这里执行
        //other_tasks();
    }
}

//MARK: - main

/**
  * @brief 主函数
  * @retval 无
  */
int main(void) {
    //Test_Led();
    //Test_Key();
    //Test_Flash();
    Test_SD();
}
