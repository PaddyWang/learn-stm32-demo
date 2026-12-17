#include "stm32f1xx_hal.h"
#include "Encoder.h"

static int16_t Encoder_Num = 0;

void Encoder_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();

  GPIO_InitStruct.Pin = Encoder_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Encoder_GPIO_Port, &GPIO_InitStruct);

  /* 设置优先级：抢占优先级为 2，子优先级为 0 */
  HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
  /* 使能中断通道 */
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  /* 设置优先级：抢占优先级为 2，子优先级为 0 */
  HAL_NVIC_SetPriority(EXTI1_IRQn, 2, 1);
  /* 使能中断通道 */
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);
}

int16_t Encoder_Get(void)
{
  int16_t num = Encoder_Num;
  Encoder_Num = 0; // 读取后清零
  return num;
}

void EXTI0_IRQHandler(void)
{
    if (__HAL_GPIO_EXTI_GET_IT(Encoder_Pin_A) != RESET)
    {
        // 处理编码器A信号
        if (HAL_GPIO_ReadPin(Encoder_GPIO_Port, Encoder_Pin_A) == GPIO_PIN_RESET)
        {
          if (HAL_GPIO_ReadPin(Encoder_GPIO_Port, Encoder_Pin_B) == GPIO_PIN_RESET)
          {
            Encoder_Num--; // 编码器逆时针旋转，计数器减一
          }
        }
        __HAL_GPIO_EXTI_CLEAR_IT(Encoder_Pin_A); // 清除中断标志位
    }
}

void EXTI1_IRQHandler(void)
{
    if (__HAL_GPIO_EXTI_GET_IT(Encoder_Pin_B) != RESET)
    {
        // 处理编码器B信号
        if (HAL_GPIO_ReadPin(Encoder_GPIO_Port, Encoder_Pin_B) == GPIO_PIN_RESET)
        {
          if (HAL_GPIO_ReadPin(Encoder_GPIO_Port, Encoder_Pin_A) == GPIO_PIN_RESET)
          {
            Encoder_Num++; // 编码器顺时针旋转，计数器加一
          }
        }
        __HAL_GPIO_EXTI_CLEAR_IT(Encoder_Pin_B); // 清除中断标志位
    }
}