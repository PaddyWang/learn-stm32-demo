#ifndef __IC_H
#define __IC_H

#include "stm32f1xx_hal.h"

void IC_Init(uint32_t Channel);
uint32_t IC_GetFreq ();

#endif
