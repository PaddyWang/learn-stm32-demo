#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_tim.h"
#include "main.h"
#include "PWM.h"

static TIM_HandleTypeDef htim = {0};
static uint32_t PWM_Channel;

// 内部计数器模式初始化
void PWM_Init(uint32_t Channel, uint16_t Period)
{
  PWM_Channel = Channel;

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  // 1. 开启时钟
  __HAL_RCC_TIM2_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  // // 打开AFIO时钟
  // __HAL_RCC_AFIO_CLK_ENABLE();
  // // 重映射引脚 TIM2_CH1：PA0 -> PA15
  // __HAL_AFIO_REMAP_TIM2_PARTIAL_1();
  // // 关闭 JTAG，保留 SWD 调试，释放 PA15
  // __HAL_AFIO_REMAP_SWJ_NOJTAG();
  // GPIO_InitStruct.Pin = GPIO_PIN_15;

  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  // 3. 配置定时器
  htim.Instance = TIM2;
  htim.Init.Prescaler = 80 - 1;          // 8 MHz / 8 = 1 MHz，每计数 1 us
  htim.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim.Init.Period = Period - 1;       // 20000 个计数对应 20 ms
  htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE; // 推荐使能
  if (HAL_TIM_PWM_Init(&htim) != HAL_OK)
  {
    Error_Handler();
  }

  // 4. 配置 PWM 通道
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0; // CCR  设置占空比
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

  if (HAL_TIM_PWM_ConfigChannel(&htim, &sConfigOC, PWM_Channel) != HAL_OK)
  {
    Error_Handler();
  }

  // 5. 启动 PWM 输出
  if (HAL_TIM_PWM_Start(&htim, PWM_Channel) != HAL_OK)
  {
    Error_Handler();
  }
}

// 改变占空比
void PWM_SetCompare(uint16_t Compare)
{
  __HAL_TIM_SET_COMPARE(&htim, PWM_Channel, Compare);
}

// 改变频率
void PWM_SetPrescaler(uint16_t Prescaler)
{
  __HAL_TIM_SET_PRESCALER(&htim, Prescaler);
  HAL_TIM_GenerateEvent(&htim, TIM_EVENTSOURCE_UPDATE);
}
