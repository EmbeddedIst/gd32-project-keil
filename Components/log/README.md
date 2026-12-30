# log

日志组件.

## 先初始化

```c
#define DEBUG                       /* 定义 DEBUG 表示打开调试信息输出 */
#define LOG_LEVEL LOG_LEVEL_WARN     /* 本文件输出全部日志 */
#include "log.h"

/**
 * 日志输出方法
 * @param data 
 * @param len 
 */
void log_output(const char *data, size_t len) {
    printf("%.*s", (int) len, data); /* data 没有 '\0' 结尾保证，必须限定长度 */
}

log_init(log_output);
```

##

```c
LOG_I("app", "system start");
LOG_D("tmp102", "temp = %ld mdeg", (long)t);
```