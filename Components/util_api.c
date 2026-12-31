//
// Created by angcyo on 2026-12-31 周四.
//

#include "util_api.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include <stddef.h>
#include <stdio.h>
#define U8_SIZE 128

static const char *u16_to_u8(char *buf, const size_t size, const unsigned short *s) {
    size_t n = 0;
    if (s == NULL) return "(null)";
    for (; *s; s++) {
        unsigned c = *s;
        if (c >= 0xD800 && c <= 0xDFFF) c = '?'; /* 不处理代理对 */
        const size_t len = c < 0x80 ? 1 : c < 0x800 ? 2 : 3;
        if (n + len >= size) break; /* 不截断半个字符 */
        if (len == 1) {
            buf[n++] = (char) c;
        } else if (len == 2) {
            buf[n++] = (char) (0xC0 | c >> 6);
            buf[n++] = (char) (0x80 | (c & 0x3F));
        } else {
            buf[n++] = (char) (0xE0 | c >> 12);
            buf[n++] = (char) (0x80 | ((c >> 6) & 0x3F));
            buf[n++] = (char) (0x80 | (c & 0x3F));
        }
    }
    buf[n] = '\0';
    return buf;
}

static const char *u8_same(const char *buf, const size_t size, const char *s) {
    (void) buf;
    (void) size;
    return s ? s : "(null)";
}

#define TC_U8(s) _Generic((s),                  \
    char *:                 u8_same,            \
    const char *:           u8_same,            \
    unsigned short *:       u16_to_u8,          \
    const unsigned short *: u16_to_u8           \
)((char[U8_SIZE]){0}, U8_SIZE, (s))

extern result_t make_result(const bool success, const char *fmt, ...) {
    result_t ret = {.success = success};
    va_list ap;

    va_start(ap, fmt);
    if (vsnprintf(ret.message, sizeof ret.message, fmt, ap) < 0)
        ret.message[0] = '\0';
    va_end(ap);

    return ret;
}

/** 取 ch 前面的部分。找不到 ch 或缓冲区不够时返回 false
 * ```c
 * char head[16];
 * str_before("1:/log/a.txt", ':', head, sizeof(head));   // "1"
 * ```
 */
extern bool str_before(const char *src, const char ch, char *out, const size_t out_size) {
    if (src == NULL || out == NULL || out_size == 0 || ch == '\0') {
        return false;
    }
    out[0] = '\0';
    const char *p = strchr(src, ch);
    if (p == NULL || (size_t) (p - src) >= out_size) {
        return false;
    }
    memcpy(out, src, (size_t) (p - src));
    out[p - src] = '\0';
    return true;
}

/** 取 ch 后面的部分。返回指向原串内部的指针, 找不到返回 NULL
 * ```c
 * const char *tail = str_after("1:/log/a.txt", ':');     // "/log/a.txt"
 * ```
 */
extern const char *str_after(const char *src, const char ch) {
    if (src == NULL || ch == '\0') {
        return NULL;
    }
    const char *p = strchr(src, ch);
    return p ? p + 1 : NULL;
}

extern const unsigned short *u16_strchr(const unsigned short *s, const unsigned short ch) {
    for (; *s; s++) {
        if (*s == ch) return s;
    }
    return NULL;
}

extern bool u16_str_before(const unsigned short *src, const unsigned short ch, unsigned short *out,
                           const size_t out_size) {
    if (src == NULL || out == NULL || out_size == 0 || ch == 0) return false;
    out[0] = 0;
    const unsigned short *p = u16_strchr(src, ch);
    if (p == NULL || (size_t) (p - src) >= out_size) return false;
    memcpy(out, src, (size_t) (p - src) * sizeof *out); /* 按字节数复制 */
    out[p - src] = 0;
    return true;
}

extern const unsigned short *u16_str_after(const unsigned short *src, const unsigned short ch) {
    if (src == NULL || ch == 0) return NULL;
    const unsigned short *p = u16_strchr(src, ch);
    return p ? p + 1 : NULL;
}

#define tc_str_before(src, ch, out, n) _Generic((src),    \
    char *:                 str_before,                   \
    const char *:           str_before,                   \
    unsigned short *:       u16_str_before,               \
    const unsigned short *: u16_str_before)((src), (ch), (out), (n))

#define tc_str_after(src, ch) _Generic((src),             \
    char *:                 str_after,                    \
    const char *:           str_after,                    \
    unsigned short *:       u16_str_after,                \
    const unsigned short *: u16_str_after)((src), (ch))

/**
 * @param s 字符串
 * @return 字符串长度
 */
extern size_t u16_strlen(const unsigned short *s) {
    const unsigned short *p = s;
    while (*p) p++;
    return (size_t) (p - s);
}

#define tc_strlen(s) _Generic((s),          \
    char *:                 strlen,         \
    const char *:           strlen,         \
    unsigned short *:       u16_strlen,     \
    const unsigned short *: u16_strlen      \
)(s)
