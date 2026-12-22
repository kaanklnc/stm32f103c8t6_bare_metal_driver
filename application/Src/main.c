#include "stm32f103xx.h"
#include "gpio.h"
static void delay(volatile uint32_t count)
{
	while (count--);
}
int main(void)
{
	RCC_SystemClock_72MHz();
	GPIO_Init_TypeDef_t led = {0};
	RCC_GPIOC_CLK_ENABLE();
	led.pinNumber = GPIO_PIN_13;
	led.mode      = GPIO_MODE_OUTPUT_PP;
	led.speed     = GPIO_SPEED_2MHZ;
	GPIO_Init(GPIOC, &led);
	while (1)
		{
			GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_Pin_Reset); /* PC13 aktif-LOW: LED YANAR */
			delay(500000U);
			GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_Pin_Set);   /* LED SONER */
			delay(500000U);
		}
}
