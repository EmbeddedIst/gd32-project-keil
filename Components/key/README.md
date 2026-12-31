# key

`按键`组件

## 先初始化

```c
KEY_GPIO_Config();

SysTick_Config(SystemCoreClock / 1000U);  /* 1ms；app_init 已配置过就删掉 */
```

## 按键扫描

```c
/* gd32h7xx_it.c：如果已有 SysTick_Handler，只把这几行加进去 */
void SysTick_Handler(void)
{
    static uint8_t ms;
    if (++ms >= KEY_SCAN_MS) {
        ms = 0;
        key_scan();
    }
}
```

## 派发按键回调

```c
// 主循环
while (1) {
    key_dispatch(); // 回调在这里执行
    //other_tasks();
}
```
