#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_tim.h"
#include "main.h"

static TIM_HandleTypeDef htim = {0};
static uint32_t PWM_Channel;

// 内部计数器模式初始化
void IC_Init(uint32_t Channel)
{
  PWM_Channel = Channel;

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  // 开启时钟
  __HAL_RCC_TIM3_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  // 配置 GPIO
  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  // 配置定时器 时机单元
  htim.Instance = TIM3;
  htim.Init.Prescaler = 8 - 1;          // PSC 预分频器
  htim.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim.Init.Period = 65536 - 1;       // ARR 自动重装值
  htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE; // 推荐使能
  if (HAL_TIM_PWM_Init(&htim) != HAL_OK)
  {
    Error_Handler();
  }

  // 初始化输入捕获单元
  TIM_IC_InitTypeDef sConfigIC = {0};
  sConfigIC.ICPolarity  = TIM_INPUTCHANNELPOLARITY_RISING; // 上升沿触发
  sConfigIC.ICSelection = TIM_ICSELECTION_DIRECTTI; // 数据通道选择  直连通道
  sConfigIC.ICPrescaler = TIM_ICPSC_DIV1; // 触发信号分频器
  sConfigIC.ICFilter    = 0x0F;
  if (HAL_TIM_IC_ConfigChannel(&htim, &sConfigIC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }

  // 配置触发源和从模式：reset
  TIM_SlaveConfigTypeDef sSlaveConfig = {0};
  sSlaveConfig.InputTrigger    = TIM_TS_TI1FP1;          // TI1 滤波后的信号
  sSlaveConfig.SlaveMode       = TIM_SLAVEMODE_RESET;     // 触发时复位计数器
  sSlaveConfig.TriggerPolarity = TIM_TRIGGERPOLARITY_RISING;
  sSlaveConfig.TriggerFilter   = 0x0F;                   // 与前面的 ICFilter 保持一致
  if (HAL_TIM_SlaveConfigSynchro(&htim, &sSlaveConfig) != HAL_OK)
  {
    Error_Handler();
  }

  // 启动定时器
  if (HAL_TIM_IC_Start(&htim, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
}

uint32_t IC_GetFreq ()
{
  return 1000000U / (HAL_TIM_ReadCapturedValue(&htim, TIM_CHANNEL_1) + 1U);
}
