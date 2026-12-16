#ifndef __KEY_H
#define __KEY_H

#include "stm32f1xx_hal.h"

#define KEY_GPIO_Port GPIOB
#define KEY_Pin GPIO_PIN_1 | GPIO_PIN_11

void Key_Init(void);
uint8_t Key_GetNum(void);

#endif
