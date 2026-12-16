#include "stm32f1xx_hal.h"
#include "LightSensor.h"

void LightSensor_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin :  */
  GPIO_InitStruct.Pin = LightSensor_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LightSensor_GPIO_Port, &GPIO_InitStruct);
}

uint8_t LightSensor_Get(void)
{
  return HAL_GPIO_ReadPin(LightSensor_GPIO_Port, LightSensor_Pin);
}