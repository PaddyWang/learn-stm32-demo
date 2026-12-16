#ifndef __Timer_H
#define __Timer_H

#include "stm32f1xx_hal.h"

void Timer_Init(void);
void Timer_ETR_Init(void);
uint16_t Timer_GetCounter(void);
uint16_t Timer_GetCount(void);

#endif
