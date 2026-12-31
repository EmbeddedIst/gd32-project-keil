#include "log.h"
#include <stdarg.h>
#include <stdio.h>

#ifndef LOG_BUF_SIZE
#define LOG_BUF_SIZE 1024
#endif

static log_output_fn s_output;

void log_init(const log_output_fn output) {
    s_output = output;
}

void log_write(const char level, const char *tag, const char *fmt, ...) {
    char buf[LOG_BUF_SIZE];
    const int limit = LOG_BUF_SIZE - 2; /* 给 \r\n 留位置 */
    va_list args;
    int n, m;

    if (s_output == NULL) return;

    n = snprintf(buf, (size_t) limit, "[%c] %s: ", level, tag);
    if (n < 0) return;
    if (n > limit - 1) n = limit - 1;

    va_start(args, fmt);
    m = vsnprintf(buf + n, (size_t) (limit - n), fmt, args);
    va_end(args);
    if (m > 0) n += m;
    if (n > limit - 1) n = limit - 1; /* 超长则截断 */

    buf[n++] = '\r';
    buf[n++] = '\n';
    s_output(buf, (size_t) n);
}

__attribute__((format(printf, 3, 4))) // GCC/Clang 参数类型检查
char *fmt_into(char *buf, const size_t size, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (vsnprintf(buf, size, fmt, ap) < 0)
        buf[0] = '\0';
    va_end(ap);
    return buf;
}

TCHAR *fmt_into_t(TCHAR *buf, const size_t size, const char *fmt, ...) {
    char tmp[FMT_SIZE * 3]; /* 一个 BMP 汉字占 3 个 UTF-8 字节 */
    const unsigned char *s = (const unsigned char *) tmp;
    size_t n = 0;
    va_list ap;

    if (size == 0) return buf;
    va_start(ap, fmt);
    if (vsnprintf(tmp, sizeof tmp, fmt, ap) < 0) tmp[0] = '\0';
    va_end(ap);

    while (*s && n + 1 < size) {
        unsigned c = *s++;
        if (c >= 0x80) {
            if ((c & 0xE0) == 0xC0 && (s[0] & 0xC0) == 0x80) {
                c = (c & 0x1F) << 6 | (s[0] & 0x3F);
                s += 1;
            } else if ((c & 0xF0) == 0xE0 && (s[0] & 0xC0) == 0x80
                       && (s[1] & 0xC0) == 0x80) {
                c = (c & 0x0F) << 12 | (s[0] & 0x3F) << 6 | (s[1] & 0x3F);
                s += 2;
            } else {
                /* 非法或超出 BMP */
                c = '?';
                while ((*s & 0xC0) == 0x80) s++;
            }
        }
        buf[n++] = (TCHAR) c;
    }
    buf[n] = 0;
    return buf;
}
