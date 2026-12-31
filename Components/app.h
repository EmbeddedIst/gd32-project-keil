//
// Created by angcyo on 2026-12-30 周三.
//

#ifndef APP_H
#define APP_H

#define DEBUG /* 定义 DEBUG 表示打开调试信息输出 */
#include <stdbool.h>
#include <stdint.h>
//#define LOG_LEVEL LOG_LEVEL_WARN     /* 本文件输出全部日志 */

/**
 * @param init_led 是否初始化LED
 * @param init_key 是否初始化按键
 * @param init_usart 是否初始化串口
 * @param init_ticks 定时器初始化值，单位毫秒. >0 表示初始化定时器
 */
void app_init(bool init_led, bool init_key, bool init_usart, int32_t init_ticks);

/**定义一个返回结构体
 * - 表示成功/失败的状态
 * - 失败时, 额外存储失败的信息
 * - 成功时, message为提示的信息
 */
typedef struct {
    bool success;
    char message[256];
} result_t;

result_t make_result(bool success, const char *fmt, ...)
__attribute__((format(printf, 2, 3)));

#define Result_OK(...)  make_result(true,  __VA_ARGS__)
#define Result_Err(...) make_result(false, __VA_ARGS__)

#endif //APP_H
