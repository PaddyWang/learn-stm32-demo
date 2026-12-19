#ifndef __PWM_H
#define __PWM_H

#include "stm32f1xx_hal.h"

void PWM_Init(uint32_t Channel, uint16_t Period);
void PWM_SetCompare(uint16_t Compare);
void PWM_SetPrescaler(uint16_t Prescaler);

#endif
