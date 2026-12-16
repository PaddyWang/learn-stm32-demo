#include "stm32f1xx_hal.h"
#include "LED.h"

void LED_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  // HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
  // HAL_GPIO_DeInit(LED_GPIO_Port, LED_Pin);

  /*Configure GPIO pin :  */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
}

void LED1_On(void)
{
  HAL_GPIO_WritePin(LED_GPIO_Port, GPIO_PIN_1, GPIO_PIN_RESET);
}

void LED1_Off(void)
{
  HAL_GPIO_WritePin(LED_GPIO_Port, GPIO_PIN_1, GPIO_PIN_SET);
}

void LED1_Toggle(void)
{
  HAL_GPIO_TogglePin(LED_GPIO_Port, GPIO_PIN_1);
}

void LED2_On(void)
{
  HAL_GPIO_WritePin(LED_GPIO_Port, GPIO_PIN_2, GPIO_PIN_RESET);
}

void LED2_Off(void)
{
  HAL_GPIO_WritePin(LED_GPIO_Port, GPIO_PIN_2, GPIO_PIN_SET);
}

void LED2_Toggle(void)
{
  HAL_GPIO_TogglePin(LED_GPIO_Port, GPIO_PIN_2);
}
