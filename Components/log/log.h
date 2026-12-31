#ifndef LOG_H
#define LOG_H

#include <stdarg.h>
#include <stddef.h>

#include "ff.h"

#define LOG_LEVEL_NONE  0
#define LOG_LEVEL_ERROR 1
#define LOG_LEVEL_WARN  2
#define LOG_LEVEL_INFO  3
#define LOG_LEVEL_DEBUG 4

/* 定义了 DEBUG 宏则全部输出，否则全部关闭；也可在编译选项中直接指定 LOG_LEVEL */
#ifndef LOG_LEVEL
#ifdef DEBUG
#define LOG_LEVEL LOG_LEVEL_DEBUG
#else
#define LOG_LEVEL LOG_LEVEL_NONE
#endif
#endif

/* 底层输出函数，由使用者提供（串口、RTT 等） */
typedef void (*log_output_fn)(const char *data, size_t len);

void log_init(log_output_fn output);

void log_write(char level, const char *tag, const char *fmt, ...);

#if LOG_LEVEL >= LOG_LEVEL_ERROR
#define LOG_E(tag, ...) log_write('E', tag, __VA_ARGS__)
#else
#define LOG_E(tag, ...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARN
#define LOG_W(tag, ...) log_write('W', tag, __VA_ARGS__)
#else
#define LOG_W(tag, ...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
#define LOG_I(tag, ...) log_write('I', tag, __VA_ARGS__)
#else
#define LOG_I(tag, ...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
#define LOG_D(tag, ...) log_write('D', tag, __VA_ARGS__)
#else
#define LOG_D(tag, ...) ((void)0)
#endif


#ifndef FMT_SIZE
/*定义一个宏, 快速返回格式化后的字符串*/
#define FMT_SIZE 256
#endif

char *fmt_into(char *buf, size_t size, const char *fmt, ...);

TCHAR *fmt_into_t(TCHAR *buf, size_t size, const char *fmt, ...);

#define FMT(...) fmt_into((char[FMT_SIZE]){0}, FMT_SIZE, __VA_ARGS__)
#define FF_FMT(...) fmt_into_t((TCHAR[FMT_SIZE]){0}, FMT_SIZE, __VA_ARGS__)

#endif
