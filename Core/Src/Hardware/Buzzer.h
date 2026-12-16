#ifndef __BUZZER_H
#define __BUZZER_H

#define BUZZER_GPIO_Port GPIOB
#define BUZZER_Pin GPIO_PIN_12

void Buzzer_Init(void);
void Buzzer_On(void);
void Buzzer_Off(void);
void Buzzer_Toggle(void);

#endif
