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

/** 应用初始化 */
void App_Init() {
    log_init(log_output);
}
