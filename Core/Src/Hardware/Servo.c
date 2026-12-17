#include "stm32f1xx_hal.h"
#include "PWM.h"

void Servo_Init(void)
{
  PWM_Init(TIM_CHANNEL_2, 20000);
}

void Servo_SetAngle(float Angle)
{
    PWM_SetCompare(Angle / 180 * 2000 + 500);
}
