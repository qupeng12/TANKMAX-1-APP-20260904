#include "key.h"

/* 1 tick = 5ms */
#define KEY_DEBOUNCE_TICK     2    // 10ms消抖
#define KEY_LONG_TICK         1200  // 6000ms长按 5ms定时器周期
#define KEY_DOUBLE_WIN_TICK   60   // 300ms双击窗口

void key_init(key_t* key, uint8_t(*read_fn)(void), key_callback_t cb)
{
    key->read = read_fn;
    key->cb = cb;
    key->tick = 0;
    key->state = 0;
    key->click_cnt = 0;
}

void key_tick(key_t* key, uint8_t key_idx)
{
    uint8_t level = key->read();

    switch(key->state)
    {
    case 0: // 空闲
        if(level == 0)
        {
            key->tick = 0;
            key->state = 1;
        }
        break;

    case 1: // 消抖
        if(level == 0)
        {
            key->tick++;
            if(key->tick >= KEY_DEBOUNCE_TICK)
            {
                key->tick = 0;
                key->state = 2;
            }
        }
        else
        {
            key->state = 0;
            key->click_cnt = 0;
        }
        break;

    case 2: // 确认按下，计时
        if(level == 0)
        {
            key->tick++;
            if(key->tick >= KEY_LONG_TICK)
            {
                // 长按3s触发回调
                if(key->cb != 0)
                {
                    key->cb(key_idx, KEY_EVT_LONG_PRESS_6S);
                }
                key->state = 3;
            }
        }
        else
        {
            key->click_cnt++;
            if(key->click_cnt == 1)
            {
                key->tick = 0;
                key->state = 4;
            }
            else
            {
                // 双击
                if(key->cb != 0)
                {
                    key->cb(key_idx, KEY_EVT_DOUBLE_CLICK);
                }
                key->click_cnt = 0;
                key->state = 0;
            }
        }
        break;

    case 3: // 长按触发后等待松手
        if(level == 1)
        {
            key->click_cnt = 0;
            key->state = 0;
        }
        break;

    case 4: // 第一次单击，等待双击窗口
        key->tick++;
        if(level == 0)
        {
            key->tick = 0;
            key->state = 1;
        }
        else if(key->tick >= KEY_DOUBLE_WIN_TICK)
        {
            // 窗口超时，判定单击
            if(key->cb != 0)
            {
                key->cb(key_idx, KEY_EVT_CLICK);
            }
            key->click_cnt = 0;
            key->state = 0;
        }
        break;
    }
}

void key_tick_all(key_t key_arr[], uint8_t key_num)
{
    if(key_num > KEY_MAX_CNT)
    {
        key_num = KEY_MAX_CNT;
    }
    for(uint8_t i = 0; i < key_num; i++)
    {
        key_tick(&key_arr[i], i);
    }
}
