#include "stm32f1xx_hal.h"
#include "CountSensor.h"

uint8_t CountSensor_Count = 0;

void CountSensor_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();

  GPIO_InitStruct.Pin = CountSensor_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(CountSensor_GPIO_Port, &GPIO_InitStruct);

  /* 设置优先级：抢占优先级为 2，子优先级为 0 */
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 2, 0);

  /* 使能中断通道 */
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

uint8_t CountSensor_Get(void)
{
  return CountSensor_Count;
}

void EXTI15_10_IRQHandler(void)
{
    if (__HAL_GPIO_EXTI_GET_IT(CountSensor_Pin) != RESET)
    {
        __HAL_GPIO_EXTI_CLEAR_IT(CountSensor_Pin); // 清除中断标志位
        CountSensor_Count++; // 计数器加一
    }
}