#include "bsp_buz.h"
#include "main.h"

static uint8_t buz_enable = 0;

void Buz_Start(void)
{
    buz_enable = 1;
}

void Buz_Stop(void)
{
    buz_enable = 0;
    HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);
}

void Buz_TIM7_ISR(void)
{
    if(buz_enable)
    {
        HAL_GPIO_TogglePin(BUZZER_GPIO_Port, BUZZER_Pin);
    }
}
