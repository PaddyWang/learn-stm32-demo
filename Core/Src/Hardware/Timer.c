#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_tim.h"
#include "Timer.h"
#include "main.h"

uint16_t count;

TIM_HandleTypeDef htim2;

// 内部计数器模式初始化
void Timer_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_TIM2_CLK_ENABLE();

  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 10000 - 1;          // 计满10000个数为1秒
  htim2.Init.Prescaler = 800 - 1;        // 预分频后计数频率为 10kHz
  htim2.Instance = TIM2;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE; // 推荐使能
  HAL_TIM_Base_Init(&htim2);

  __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE); // 清除中断标志位

    /* 设置优先级：抢占优先级为 2，子优先级为 1 */
  HAL_NVIC_SetPriority(TIM2_IRQn, 2, 1);

  /* 使能中断通道 */
  HAL_NVIC_EnableIRQ(TIM2_IRQn);

  HAL_TIM_Base_Start_IT(&htim2);
}

// 外部计数器模式初始化
void Timer_ETR_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  TIM_ClockConfigTypeDef ClockConfig = {0};

  __HAL_RCC_TIM2_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();

  /* TIM2 默认映射：PA0 = TIM2_ETR */
  __HAL_AFIO_REMAP_TIM2_DISABLE();
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 10 - 1; // 每 10 个外部脉冲产生一次更新中断
  htim2.Init.Prescaler = 0;      // 不分频，每个有效边沿计数一次
  htim2.Instance = TIM2;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }

  /* ETR 外部时钟模式 2：PA0 上升沿驱动计数器 */
  ClockConfig.ClockSource = TIM_CLOCKSOURCE_ETRMODE2;
  ClockConfig.ClockPolarity = TIM_CLOCKPOLARITY_NONINVERTED;
  ClockConfig.ClockPrescaler = TIM_CLOCKPRESCALER_DIV1;
  ClockConfig.ClockFilter = 0; // 不滤波，适用于干净的外部时钟信号
  if (HAL_TIM_ConfigClockSource(&htim2, &ClockConfig) != HAL_OK)
  {
    Error_Handler();
  }

  __HAL_TIM_SET_COUNTER(&htim2, 0);
  __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);
  HAL_NVIC_SetPriority(TIM2_IRQn, 2, 1);
  HAL_NVIC_EnableIRQ(TIM2_IRQn);

  if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
}

uint16_t Timer_GetCounter(void)
{
  return __HAL_TIM_GET_COUNTER(&htim2);
}

uint16_t Timer_GetCount(void)
{
  return count;
}

void TIM2_IRQHandler(void)
{
  if (__HAL_TIM_GET_FLAG(&htim2, TIM_FLAG_UPDATE) != RESET)
  {
    if (__HAL_TIM_GET_IT_SOURCE(&htim2, TIM_IT_UPDATE) != RESET)
    {
      __HAL_TIM_CLEAR_IT(&htim2, TIM_IT_UPDATE); // 清除中断标志位
      count++; // 增加计数
      // 在这里添加定时器中断处理代码
    }
  }
}
