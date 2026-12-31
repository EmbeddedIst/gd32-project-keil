//
// Created by angcyo on 2026-12-30 周三.
//

#include <stddef.h>
#include "key_api.h"

#include "bsp_gpio_key.h"
#include "gd32h7xx_gpio.h"

typedef struct {
    key_read_fn read;
    void *hw;
    key_cb_fn cb;
    const void *user;
    bool active_level;
    volatile bool pressed; /* 消抖后的稳定状态 */
    uint8_t cnt;
    bool armed; /* 本次按下尚未判定为长按 */
    uint8_t clicks; /* 已累计的短按次数 */
    uint16_t hold, gap; /* 按住时长 / 松开间隔 */
} key_t_;

typedef struct {
    uint8_t id;
    uint8_t ev;
    uint8_t clicks;
} msg_t;

static key_t_ keys[KEY_MAX];
static uint8_t key_num;

/* 单生产者(中断) / 单消费者(主循环) 环形队列, 适用于单核 MCU */
static volatile msg_t queue[KEY_QUEUE_SIZE];
static volatile uint8_t head, tail;

static bool sample(const key_t_ *k) {
    return k->read(k->hw) == k->active_level;
}

/**
 *
 * @param read 按键读取函数
 * @param hw 硬件抽象层
 * @param active_level 激活电平, true 表示高电平有效, false 表示低电平有效
 * @param cb 回调函数
 * @param user 用户数据
 * @return
 */
int key_register(const key_read_fn read, void *hw, const bool active_level, const key_cb_fn cb, const void *user) {
    if (read == NULL || key_num >= KEY_MAX) return -1;
    key_t_ *k = &keys[key_num];
    k->read = read;
    k->hw = hw;
    k->cb = cb;
    k->user = user;
    k->active_level = active_level;
    k->cnt = 0;
    k->armed = false;
    k->clicks = 0;
    k->pressed = sample(k); /* 上电时已按住的键不产生按下事件 */
    return key_num++;
}

static void push(const uint8_t id, const key_event_t ev, const uint8_t clicks) {
    if ((uint8_t) (head - tail) >= KEY_QUEUE_SIZE) return; /* 满则丢弃 */
    const uint8_t i = head & (KEY_QUEUE_SIZE - 1);
    queue[i].id = id;
    queue[i].ev = (uint8_t) ev;
    queue[i].clicks = clicks;
    head++; /* 先写数据, 后移动下标 */
}

static void flush_clicks(const uint8_t id) {
    if (keys[id].clicks) push(id, KEY_EV_CLICK, keys[id].clicks);
    keys[id].clicks = 0;
}

void key_scan(void) {
    for (uint8_t i = 0; i < key_num; i++) {
        key_t_ *k = &keys[i];

        /* 1. 消抖与边沿事件 */
        if (sample(k) == k->pressed) {
            k->cnt = 0;
            /* 只在电平稳定松开时累计连击间隔 */
            if (!k->pressed && k->clicks && ++k->gap >= KEY_GAP_TICKS) flush_clicks(i);
        } else if (++k->cnt >= KEY_DEBOUNCE_CNT) {
            k->cnt = 0;
            k->pressed = !k->pressed;
            if (k->pressed) {
                k->armed = true;
                k->hold = 0;
                push(i, KEY_EV_PRESS, 0);
            } else {
                push(i, KEY_EV_RELEASE, 0);
                if (k->armed && k->clicks < UINT8_MAX) k->clicks++;
                k->armed = false;
                k->gap = 0;
            }
        }

        /* 2. 长按: 先结算之前的短按, 再报长按 */
        if (k->pressed && k->armed && ++k->hold >= KEY_LONG_TICKS) {
            k->armed = false;
            flush_clicks(i);
            push(i, KEY_EV_LONG, 0);
        }
    }
}

void key_dispatch(void) {
    while (tail != head) {
        const uint8_t i = tail & (KEY_QUEUE_SIZE - 1);
        const uint8_t id = queue[i].id;
        const key_event_t ev = (key_event_t) queue[i].ev;
        const uint8_t clicks = queue[i].clicks;
        tail++;
        if (keys[id].cb) keys[id].cb(id, ev, clicks, keys[id].user);
    }
}

bool key_is_pressed(const uint8_t id) {
    return id < key_num && keys[id].pressed;
}

//--

/**
  * @brief  检测是否有按键按下
  * @param GPIOx ：x 可以是 A，B，C，D或者 E
  *	@param GPIO_Pin ：待读取的端口位
  * @retval KEY_OFF(没按下按键)、KEY_ON（按下按键）
*/
bool is_key_down(const uint32_t GPIOx, const uint16_t GPIO_Pin) {
    if (gpio_input_bit_get(GPIOx, GPIO_Pin) == KEY_ON) {
        return true;
    }
    return false;
}
