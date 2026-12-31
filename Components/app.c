#include "app.h"

#include <stdbool.h>
#include <stdio.h>

#include "bsp_gpio_key.h"
#include "bsp_gpio_led.h"
#include "bsp_usart.h"
#include "log.h"

/**
* 日志输出方法
 * @param data 日志数据
 * @param len 日志长度
 */
static void log_output(const char *data, const size_t len) {
    printf("%.*s", (int) len, data); /* data 没有 '\0' 结尾保证，必须限定长度 */
}

extern result_t make_result(const bool success, const char *fmt, ...) {
    result_t ret = {.success = success};
    va_list ap;

    va_start(ap, fmt);
    if (vsnprintf(ret.message, sizeof ret.message, fmt, ap) < 0)
        ret.message[0] = '\0';
    va_end(ap);

    return ret;
}

/**
 * @param init_led 是否初始化LED
 * @param init_key 是否初始化按键
 * @param init_usart 是否初始化串口
 * @param init_ticks 是否初始化定时器
 */
extern void app_init(const bool init_led, const bool init_key, const bool init_usart, const bool init_ticks) {
    log_init(log_output);

    if (init_led) {
        /* 初始化LED */
        LED_GPIO_Config();
    }
    if (init_key) {
        /* 按键端口初始化 */
        KEY_GPIO_Config();
    }
    if (init_usart) {
        /* 初始化串口 */
        USART_Config();
    }
    if (init_ticks) {
        /* 初始化定时器 */
        SysTick_Config(SystemCoreClock / 1000U);
    }
}
