#ifndef __KEY_H
#define __KEY_H

#include <stdint.h>

#define KEY_MAX_CNT     6   // 最大6个按键

typedef enum
{
    KEY_EVT_NONE = 0,
    KEY_EVT_CLICK,
    KEY_EVT_DOUBLE_CLICK,
    KEY_EVT_LONG_PRESS_3S
} key_evt_t;

// 回调函数原型：参数：按键序号、事件类型
typedef void (*key_callback_t)(uint8_t key_idx, key_evt_t evt);

typedef struct
{
    uint8_t(*read)(void);
    key_callback_t cb;

    uint16_t tick;
    uint8_t  state;
    uint8_t  click_cnt;
} key_t;

// 初始化单个按键，绑定读电平函数 + 回调
void key_init(key_t* key, uint8_t(*read_fn)(void), key_callback_t cb);

// 单键扫描
void key_tick(key_t* key, uint8_t key_idx);

// 批量扫描（推荐，5ms调用一次）
void key_tick_all(key_t key_arr[], uint8_t key_num);

#endif
