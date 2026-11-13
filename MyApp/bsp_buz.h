#ifndef __BSP_BUZ_H
#define __BSP_BUZ_H
#include "stm32f1xx_hal.h"

void Buz_Start(void);
void Buz_Stop(void);
void Buz_TIM7_ISR(void);

#endif
