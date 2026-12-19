#include "stm32f103xx.h"

int main(void)
{
 	RCC_GPIOC_CLK_ENABLE();

 	CLEAR_BIT(GPIOC->CRH, (0xFUL << 20U));
	SET_BIT(GPIOC->CRH, (0x2UL << 20U));

 	GPIOC->BSRR = (1UL << (13U + 16U));

	while (1)
	{
	}
}
