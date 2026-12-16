#include "stm32f1xx_hal.h"

#include "Key.h"

void Key_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  // HAL_GPIO_WritePin(KEY_GPIO_Port, KEY_Pin, GPIO_PIN_SET);
  // HAL_GPIO_DeInit(KEY_GPIO_Port, KEY_Pin);

  /*Configure GPIO pin :  */
  GPIO_InitStruct.Pin = KEY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(KEY_GPIO_Port, &GPIO_InitStruct);
}

uint8_t Key_GetNum(void)
{
  uint8_t KeyNum = 0;

  if (HAL_GPIO_ReadPin(KEY_GPIO_Port, GPIO_PIN_1) == 0)
  {
    HAL_Delay(20);
    while (HAL_GPIO_ReadPin(KEY_GPIO_Port, GPIO_PIN_1) == 0);
    HAL_Delay(20);
    KeyNum = 1;
  }
  if (HAL_GPIO_ReadPin(KEY_GPIO_Port, GPIO_PIN_11) == 0)
  {
    HAL_Delay(20);
    while (HAL_GPIO_ReadPin(KEY_GPIO_Port, GPIO_PIN_11) == 0);
    HAL_Delay(20);
    KeyNum = 2;
  }
  
  return KeyNum;
}
