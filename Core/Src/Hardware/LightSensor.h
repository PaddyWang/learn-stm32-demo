#ifndef __LIGHTSENSOR_H
#define __LIGHTSENSOR_H

#include "stm32f1xx_hal.h"

#define LightSensor_GPIO_Port GPIOB
#define LightSensor_Pin GPIO_PIN_13

void LightSensor_Init(void);
uint8_t LightSensor_Get(void);

#endif
