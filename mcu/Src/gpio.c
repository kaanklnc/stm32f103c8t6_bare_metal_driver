#include "gpio.h"



void GPIO_Init(GPIO_TypeDef_t *GPIOx,GPIO_Init_TypeDef_t *GPIO_ConfigStruct)
{

	 uint32_t position;
	 uint32_t fakePosition = 0 ;
	 uint32_t lastPosition = 0 ;
	 uint32_t cnf = 0U;
	 uint32_t modeBits = 0U;
     uint32_t pinConfig = 0U;

     if (GPIO_ConfigStruct->mode < GPIO_MODE_OUTPUT_PP)
    			 {
    				 modeBits = 0U;
    			     if (GPIO_ConfigStruct->mode == GPIO_MODE_INPUT_PULLDOWN)
    			         cnf = 2U;
    			     else
    			         cnf = GPIO_ConfigStruct->mode;
    			 }
    			 else
    			 {
    				 modeBits = GPIO_ConfigStruct->speed;
    			     cnf = GPIO_ConfigStruct->mode - GPIO_MODE_OUTPUT_PP;
    			 }

    			 pinConfig = (cnf << 2U) | (modeBits & 0x3U);

     for(position = 0 ; position < 16 ; position++)
	 {
		 fakePosition =  (0x1 << position);
		 lastPosition = (uint32_t)(GPIO_ConfigStruct->pinNumber) & fakePosition ;

		 if(fakePosition == lastPosition)
		 {
			 if (position < 8U)
			 	{
			 		/* Pin 0..7 -> CRL */
			 		uint32_t tempValue = GPIOx->CRL;
			 		tempValue &= ~(0xFUL << (position * 4U));
			 		tempValue |=  (pinConfig << (position * 4U));
			 		GPIOx->CRL = tempValue;
			 	}
			 	else
			 	{
			 		/* Pin 8..15 -> CRH */
			 		uint32_t tempValue = GPIOx->CRH;
			 		tempValue &= ~(0xFUL << ((position - 8U) * 4U));
			 		tempValue |=  (pinConfig << ((position - 8U) * 4U));
			 		GPIOx->CRH = tempValue;
			 	}

			 if (GPIO_ConfigStruct->mode == GPIO_MODE_INPUT_PULLUP)
			 {
			     GPIOx->BSRR = fakePosition;
			 }
			 else if (GPIO_ConfigStruct->mode == GPIO_MODE_INPUT_PULLDOWN)
			 {
			     GPIOx->BRR = fakePosition;
			 }



		 }
	 }
}


/*
 * @brief GPIO_WritePin , read the pin of GPIOx Port
 * @param GPIOx     = GPIO Port Base Address
 * @param pinNumber = GPIO Pin Numbers 0 - 15
 * @param pinState  = GPIO_Pin_Set or GPIO_Pin_Reset
 * @retval GPIO_Write_Pin
 *
 *
 */
void GPIO_WritePin(GPIO_TypeDef_t *GPIOx ,uint16_t pinNumber, GPIO_PinState_t pinState)
{

	if(pinState == GPIO_Pin_Set)
	{
		GPIOx->BSRR = pinNumber;

	}
	else
	{
		GPIOx->BSRR = ((uint32_t)pinNumber << 16U);
	}
}

/*
 * @brief GPIO_WritePin , makes pin High or Low
 * @param GPIOx     = GPIO Port Base Address
 * @param pinNumber = GPIO Pin Numbers 0 - 15
 * @retval GPIO_PinState_t
   *
 */
GPIO_PinState_t GPIO_ReadPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
   GPIO_PinState_t bitStatus = GPIO_Pin_Reset;

   if((GPIOx->IDR & pinNumber) != GPIO_Pin_Reset)
   {
	   bitStatus = GPIO_Pin_Set;
   }
   return bitStatus;
}
/*
 * @brief GPIO_Toggle_Pin , makes pin toggle
 * @param GPIOx     = GPIO Port Base Address
 * @param pinNumber = GPIO Pin Numbers 0 - 15
 * @retval GPIO_PinState_t
   *
 */
void GPIO_TogglePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	uint32_t tempODRRegister = GPIOx->ODR;
	GPIOx->BSRR = ( (tempODRRegister & pinNumber) << 16U ) | (~tempODRRegister & pinNumber);
}
