#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include "log.h"

/**
* 日志输出方法
 * @param data 日志数据
 * @param len 日志长度
 */
static void log_output(const char *data, const size_t len) {
    printf("%.*s", (int) len, data); /* data 没有 '\0' 结尾保证，必须限定长度 */
}

Result_t make_result(const bool success, const char *fmt, ...) {
    Result_t ret = {.success = success};
    va_list ap;

    va_start(ap, fmt);
    if (vsnprintf(ret.message, sizeof ret.message, fmt, ap) < 0)
        ret.message[0] = '\0';
    va_end(ap);

    return ret;
}

/** 应用初始化 */
void App_Init() {
    log_init(log_output);
}
