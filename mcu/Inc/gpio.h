

#ifndef INC_GPIO_H_
#define INC_GPIO_H_

#include "stm32f103xx.h"

/*
 *
 * @def_group GPIO_Pins
 *
 *
 */

#define GPIO_PIN_0     (uint16_t)(0x0001)  /*!<  GPIO Pin 0 Selected  */
#define GPIO_PIN_1     (uint16_t)(0x0002)  /*!<  GPIO Pin 1 Selected  */
#define GPIO_PIN_2     (uint16_t)(0x0004)  /*!<  GPIO Pin 2 Selected  */
#define GPIO_PIN_3     (uint16_t)(0x0008)  /*!<  GPIO Pin 3 Selected  */
#define GPIO_PIN_4     (uint16_t)(0x0010)  /*!<  GPIO Pin 4 Selected  */
#define GPIO_PIN_5     (uint16_t)(0x0020)  /*!<  GPIO Pin 5 Selected  */
#define GPIO_PIN_6     (uint16_t)(0x0040)  /*!<  GPIO Pin 6 Selected  */
#define GPIO_PIN_7     (uint16_t)(0x0080)  /*!<  GPIO Pin 7 Selected  */
#define GPIO_PIN_8     (uint16_t)(0x0100)  /*!<  GPIO Pin 8 Selected  */
#define GPIO_PIN_9     (uint16_t)(0x0200)  /*!<  GPIO Pin 9 Selected  */
#define GPIO_PIN_10    (uint16_t)(0x0400)  /*!<  GPIO Pin 10 Selected  */
#define GPIO_PIN_11    (uint16_t)(0x0800)  /*!<  GPIO Pin 11 Selected  */
#define GPIO_PIN_12    (uint16_t)(0x1000)  /*!<  GPIO Pin 12 Selected  */
#define GPIO_PIN_13    (uint16_t)(0x2000)  /*!<  GPIO Pin 13 Selected  */
#define GPIO_PIN_14    (uint16_t)(0x4000)  /*!<  GPIO Pin 14 Selected  */
#define GPIO_PIN_15    (uint16_t)(0x8000)  /*!<  GPIO Pin 15 Selected  */
#define GPIO_PIN_All   (uint16_t)(0xFFFF)  /*!<  GPIO Pin ALL Selected */


/*
 * @def_group GPIO_Modes (STM32F103)
 *
 */
#define GPIO_MODE_INPUT_ANALOG      (0x0U)  /* INPUT  ANALOG   (PA0 ADC)              */
#define GPIO_MODE_INPUT_FLOATING    (0x1U)  /* INPUT FLOATING  (UART RX, SPI MISO)    */
#define GPIO_MODE_INPUT_PULLUP      (0x2U)  /* INPUT PULLUP    (PB1 button -> ODR=1)  */
#define GPIO_MODE_INPUT_PULLDOWN    (0x3U)  /* INPUT PULLDOWN  (ODR=0)                */

#define GPIO_MODE_OUTPUT_PP         (0x4U)  /* Output Push-Pull (LED, CS, L298N)   */
#define GPIO_MODE_OUTPUT_OD         (0x5U)  /* Output Open-Drain                   */
#define GPIO_MODE_AF_PP             (0x6U)  /* AF Push-Pull (SPI, UART TX, PWM)    */
#define GPIO_MODE_AF_OD             (0x7U)  /* AF Open-Drain (PB6/PB7 I2C)         */

/*
 *
 * @def_group GPIO_Speed (RM0008 MODE[1:0])
 *
 */
#define GPIO_SPEED_10MHZ    (0x1U)  /* 01: Output max 10 MHz */
#define GPIO_SPEED_2MHZ     (0x2U)  /* 10: Output max 2 MHz  */
#define GPIO_SPEED_50MHZ    (0x3U)  /* 11: Output max 50 MHz */


typedef enum {
	GPIO_Pin_Reset = 0x0U ,
	GPIO_Pin_Set = !GPIO_Pin_Reset,
}GPIO_PinState_t;

typedef struct {
	uint32_t  pinNumber; /*!< GPIO Pin Numbers @def_group GPIO_Pins */
	uint32_t  mode;
	uint32_t  speed;
}GPIO_Init_TypeDef_t;

void GPIO_Init(GPIO_TypeDef_t *GPIOx,GPIO_Init_TypeDef_t *GPIO_ConfigStruct);
void GPIO_WritePin(GPIO_TypeDef_t *GPIOx ,uint16_t pinNumber, GPIO_PinState_t pinState);

GPIO_PinState_t GPIO_ReadPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber);

void GPIO_TogglePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber);

#endif /* INC_GPIO_H_ */
