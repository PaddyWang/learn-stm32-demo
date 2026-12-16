#ifndef __COUNT_SENSOR_H
#define __COUNT_SENSOR_H

#include "stm32f1xx_hal.h"

#define CountSensor_GPIO_Port GPIOB
#define CountSensor_Pin GPIO_PIN_14

void CountSensor_Init(void);
uint8_t CountSensor_Get(void);

#endif
