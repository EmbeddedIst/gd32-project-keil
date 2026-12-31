//
// Created by angcyo on 2026-12-30 周三.
//

#ifndef KEY_API_H
#define KEY_API_H

#include <stdbool.h>
#include <stdint.h>

#define KEY_MAX            8   /* 最多按键数 */
#define KEY_QUEUE_SIZE    16   /* 必须是 2 的幂, 且 <= 128 */
#define KEY_SCAN_MS        5   /* 扫描间隔 ms */
#define KEY_DEBOUNCE_CNT   (20 / KEY_SCAN_MS)   /* 连续 4 次一致才认定; 5ms 扫描一次即约 20ms */
#define KEY_LONG_TICKS     (1000 / KEY_SCAN_MS)   /* 长按阈值: 200 x 5ms = 1s */
#define KEY_GAP_TICKS      (300 / KEY_SCAN_MS)    /* 连击最大间隔: 60 x 5ms = 300ms */

typedef enum {
    KEY_EV_PRESS, /* 按下 */
    KEY_EV_RELEASE, /* 抬起 */
    KEY_EV_LONG, /* 长按, 每次按住只触发一次 */
    KEY_EV_CLICK /* 短按结束, clicks = 1 单击, 2 双击, 3 三击... */
} key_event_t;

typedef bool (*key_read_fn)(const void *hw); /* 返回引脚电平 */
/* clicks 仅在 KEY_EV_CLICK 时非 0 */
typedef void (*key_cb_fn)(uint8_t id, key_event_t ev, uint8_t clicks, const void *user);

/** 注册按键, 返回按键 id, 失败返回 -1。须在启动扫描定时器之前调用 */
int key_register(key_read_fn read, void *hw, bool active_level, key_cb_fn cb, const void *user);

void key_scan(void); /* 周期调用 (定时器中断), 只采样、消抖、入队 */
void key_dispatch(void); /* 主循环调用, 在此执行回调 */
bool key_is_pressed(uint8_t id);

/**
  * @brief  检测是否有按键按下
  * @param GPIOx ：x 可以是 A，B，C，D或者 E
  *	@param GPIO_Pin ：待读取的端口位
  * @retval KEY_OFF(没按下按键)、KEY_ON（按下按键）
*/
bool is_key_down(uint32_t GPIOx, uint16_t GPIO_Pin);

#endif //KEY_API_H
