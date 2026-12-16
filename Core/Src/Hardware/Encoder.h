#ifndef __ENCODER_H
#define __ENCODER_H

#include "stm32f1xx_hal.h"

#define Encoder_GPIO_Port GPIOB
#define Encoder_Pin_A GPIO_PIN_0
#define Encoder_Pin_B GPIO_PIN_1
#define Encoder_Pin Encoder_Pin_A | Encoder_Pin_B

void Encoder_Init(void);
int16_t Encoder_Get(void);

#endif
