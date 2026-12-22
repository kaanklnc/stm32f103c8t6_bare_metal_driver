#include "rcc.h"

/*
 * @brief RCC_SystemClock_72MHz , configures system clock to 72 MHz using 8 MHz HSE and PLL x9
 *        SYSCLK = 72 MHz, AHB = 72 MHz, APB1 = 36 MHz, APB2 = 72 MHz, ADC = 12 MHz
 * @retval None
 */
void RCC_SystemClock_72MHz(void)
{
	/* Enable 8 MHz HSE and wait until ready */
	SET_BIT(RCC->CR, RCC_CR_HSEON);
	while (READ_BIT(RCC->CR, RCC_CR_HSERDY) == 0U);

	/* Enable Flash Prefetch Buffer and set 2 Wait States for 72 MHz */
	SET_BIT(FLASH->ACR, FLASH_ACR_PRFTBE);
	CLEAR_BIT(FLASH->ACR, FLASH_ACR_LATENCY_Msk);
	SET_BIT(FLASH->ACR, FLASH_ACR_LATENCY_2WS);

	/* Configure AHB=/1, APB1=/2, APB2=/1, ADC=/6, PLLSRC=HSE, PLLMUL=x9 */
	uint32_t tempValue = RCC->CFGR;
	tempValue &= ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk |
	               RCC_CFGR_ADCPRE_Msk | RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMUL_Msk);
	tempValue |=  (RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_ADCPRE_DIV6 |
	               RCC_CFGR_PLLSRC_HSE | RCC_CFGR_PLLMUL_9);
	RCC->CFGR = tempValue;

	/* Enable PLL and wait until locked */
	SET_BIT(RCC->CR, RCC_CR_PLLON);
	while (READ_BIT(RCC->CR, RCC_CR_PLLRDY) == 0U);

	/* Select PLL as SYSCLK source and wait until hardware confirms */
	CLEAR_BIT(RCC->CFGR, RCC_CFGR_SW_Msk);
	SET_BIT(RCC->CFGR, RCC_CFGR_SW_PLL);
	while (READ_BIT(RCC->CFGR, RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_PLL);
}
