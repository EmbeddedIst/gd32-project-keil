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
