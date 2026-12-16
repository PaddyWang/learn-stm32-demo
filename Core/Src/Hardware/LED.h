#ifndef __LED_H
#define __LED_H

#define LED_GPIO_Port GPIOA
#define LED_Pin GPIO_PIN_1 | GPIO_PIN_2

void LED_Init(void);

void LED1_On(void);
void LED1_Off(void);
void LED2_On(void);
void LED2_Off(void);
void LED1_Toggle(void);
void LED2_Toggle(void);
#endif
