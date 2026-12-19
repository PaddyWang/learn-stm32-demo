#include "main.h"

// #include "Hardware/LED.h"
// #include "Hardware/Key.h"
// #include "Hardware/Buzzer.h"
// #include "Hardware/LightSensor.h"
#include "Hardware/OLED.h"
// #include "Hardware/CountSensor.h"
// #include "Hardware/Encoder.h"
// #include "Hardware/Timer.h"
#include "Hardware/PWM.h"
// #include "Hardware/Servo.h"
// #include "Hardware/Motor.h"
#include "Hardware/IC.h"

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);


/**
  * @brief  The application entry point.
  * @retval int
  */
// int16_t num = 0;
uint8_t KeyNum;
// float Angle;
int8_t Speed;

int main(void)
{
  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  // LED_Init();
  // Key_Init();
  // Buzzer_Init();
  // LightSensor_Init();
  // Timer_ETR_Init();
  OLED_Init();
  // Servo_Init();
  // Motor_Init();
  // CountSensor_Init();
  IC_Init(TIM_CHANNEL_1);
  PWM_Init(TIM_CHANNEL_1, 100);
  PWM_SetPrescaler(80 - 1); // Freq = 8MHZ / (PSC + 1) / 100
  PWM_SetCompare(50);       // Duty = CCR / 100
  // Encoder_Init();
  // OLED_ShowString(1, 1, "Count:");
  // OLED_ShowString(2, 1, "Num:");
  // OLED_ShowString(1, 1, "Angle:");
  OLED_ShowString(1, 1, "Freq:");
  
  while (1)
  {
    OLED_ShowNum(1, 6, IC_GetFreq(), 5);
    // OLED_ShowNum(1, 7, Timer_GetCount(), 5);
    // OLED_ShowNum(2, 7, Timer_GetCounter(), 5);
    // OLED_ShowNum(2, 7, Timer_GetCounter(), 5);

    // num += Encoder_Get(); // 获取编码器的计数值
    // OLED_ShowSignedNum(3, 5, num, 5);
    // if (LightSensor_Get() == 1) {
    //   Buzzer_On();
    // } else {
    //   Buzzer_Off();
    // }

    // for (uint16_t i = 0; i < 100; i++) {
    //   PWM_SetCompare(i);
    //   HAL_Delay(10);
    // }
    // for (uint16_t i = 0; i < 100; i++) {
    //   PWM_SetCompare(100 - i);
    //   HAL_Delay(10);
    // }

    // KeyNum = Key_GetNum();
    // if (KeyNum == 1)
    // {
    //   Angle += 30;
    //   if (Angle > 180)
    //   {
    //     Angle = 0;
    //   }
    //   Servo_SetAngle(Angle);
    //   OLED_ShowNum(1, 7, Angle, 3);
    // }
    // if (KeyNum == 1)
    // {
    //   Speed += 20;
    //   if (Speed > 100)
    //   {
    //     Speed = -100;
    //   }
    // }
    // Motor_SetSpeed(Speed);
    // OLED_ShowSignedNum(1, 7, Speed, 3);
  }
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

