//
// Created by angcyo on 2026-12-30 周三.
//

#ifndef APP_H
#define APP_H

#define DEBUG /* 定义 DEBUG 表示打开调试信息输出 */
#include <stdbool.h>
#include <stdio.h>
//#define LOG_LEVEL LOG_LEVEL_WARN     /* 本文件输出全部日志 */

/**
 * @param init_led 是否初始化LED
 * @param init_key 是否初始化按键
 * @param init_usart 是否初始化串口
 * @param init_ticks 是否初始化定时器
 */
extern void app_init(bool init_led, bool init_key, bool init_usart, bool init_ticks);

//--


#endif //APP_H
