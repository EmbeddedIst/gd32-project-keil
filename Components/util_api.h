//
// Created by angcyo on 2026-12-31 周四.
//

#ifndef UTIL_API_H
#define UTIL_API_H
#include <stdbool.h>
#include <stdio.h>

/**定义一个返回结构体
 * - 表示成功/失败的状态
 * - 失败时, 额外存储失败的信息
 * - 成功时, message为提示的信息
 */
typedef struct {
    bool success;
    char message[256];
} result_t;

extern result_t make_result(bool success, const char *fmt, ...)
__attribute__((format(printf, 2, 3)));

#define Result_OK(...)  make_result(true,  __VA_ARGS__)
#define Result_Err(...) make_result(false, __VA_ARGS__)

//--

/** 取 ch 前面的部分。找不到 ch 或缓冲区不够时返回 false
 * ```c
 * char head[16];
 * str_before("1:/log/a.txt", ':', head, sizeof(head));   // "1"
 * ```
 */
extern bool str_before(const char *src, char ch, char *out, size_t out_size);

/** 取 ch 后面的部分。返回指向原串内部的指针, 找不到返回 NULL
 * ```c
 * const char *tail = str_after("1:/log/a.txt", ':');     // "/log/a.txt"
 * ```
 */
extern const char *str_after(const char *src, char ch);

extern const unsigned short *u16_strchr(const unsigned short *s, unsigned short ch);

extern bool u16_str_before(const unsigned short *src, unsigned short ch, unsigned short *out, size_t out_size);

extern const unsigned short *u16_str_after(const unsigned short *src, unsigned short ch);

/**
 * @param s 字符串
 * @return 字符串长度
 */
extern size_t u16_strlen(const unsigned short *s);

#endif //UTIL_API_H
