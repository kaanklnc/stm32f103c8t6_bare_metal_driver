/*
 * stm32f103xx.h
 *
 *  Created on: 16 Ara 2026
 *      Author: Kaan Kılınç
 */

#ifndef STM32F103XX_H_
#define STM32F103XX_H_
#include  <stdint.h>

#define _IO volatile

#define SET_BIT(REG , BIT)        ( (REG)   |=   (BIT)  )
#define CLEAR_BIT(REG , BIT)      ( (REG)   &=  ~(BIT)  )
#define READ_BIT(REG, BIT)        ( (REG)   &    (BIT)  )
#define UNUSED(x)                 ((void)(x))
/*
 *
 * Memory Base Address
 *
 */

#define FLASH_BASE_ADDR    (0x08000000UL)                        /* Flash Base Address (medium density devices)(64 KB)          */
#define SRAM_BASE_ADDR     (0x20000000UL)                        /* SRAM  Base Address  (20 KB)                                 */

/*
 *
 * Peripheral Base Addresses
 *
 */

#define PERIPH_BASE_ADDR   (0x40000000UL)                         /* Base Addresses for all peripherals          */
#define APB1_BASE_ADDR     PERIPH_BASE_ADDR                       /* APB1 Bus Domain Base Addresses              */
#define APB2_BASE_ADDR     (PERIPH_BASE_ADDR + (0x00010000UL))    /* APB2 Bus Domain Base Addresses              */
#define AHB_BASE_ADDR      (PERIPH_BASE_ADDR + (0x00018000UL))    /* AHB Bus Domain Base Addresses               */

/*
 *
 * APB1 Peripherals Base Addresses
 *
 */
#define TIM2_BASE_ADDR    (APB1_BASE_ADDR + (0x00000000UL) )       /* TIM2 Base Addresses        */
#define TIM3_BASE_ADDR    (APB1_BASE_ADDR + (0x00000400UL) )       /* TIM3 Base Addresses        */
#define TIM4_BASE_ADDR    (APB1_BASE_ADDR + (0x00000800UL) )       /* TIM4 Base Addresses        */


#define SPI2_BASE_ADDR    (APB1_BASE_ADDR + (0x00003800UL) )       /* SPI2 Base Addresses        */

#define USART2_BASE_ADDR  (APB1_BASE_ADDR + (0x00004400UL) )       /* USART2 Base Addresses      */

#define I2C1_BASE_ADDR    (APB1_BASE_ADDR + (0x00005400UL) )       /* I2C1 Base Addresses        */
#define I2C2_BASE_ADDR    (APB1_BASE_ADDR + (0x00005800UL) )       /* I2C2 Base Addresses        */


/*
 *
 * APB2 Peripherals Base Addresses
 *
 */

#define AFIO_BASE_ADDR     (APB2_BASE_ADDR + (0x00000000UL))     /* AFIO Base Addresses           */
#define EXTI_BASE_ADDR     (APB2_BASE_ADDR + (0x00000400UL))     /* EXTI Base Addresses           */

#define GPIOA_BASE_ADDR    (APB2_BASE_ADDR + (0x00000800UL))    /* GPIOA Base Addresses          */
#define GPIOB_BASE_ADDR    (APB2_BASE_ADDR + (0x00000C00UL))    /* GPIOB Base Addresses          */
#define GPIOC_BASE_ADDR    (APB2_BASE_ADDR + (0x00001000UL))    /* GPIOC Base Addresses          */
#define GPIOD_BASE_ADDR    (APB2_BASE_ADDR + (0x00001400UL))    /* GPIOD Base Addresses          */

#define ADC1_BASE_ADDR     (APB2_BASE_ADDR + 0x00002400UL)      /* ADC1 Base Addresses          */
#define ADC2_BASE_ADDR     (APB2_BASE_ADDR + 0x00002800UL)      /* ADC2 Base Addresses          */


/*
 *
 * AHB Peripherals Base Addresses
 *
 */

#define SDIO_BASE_ADDR               ( AHB_BASE_ADDR    + (0x00000000UL) ) /* SDIO Base Addresses                    */
#define DMA1_BASE_ADDR               ( PERIPH_BASE_ADDR + (0x00020000UL) ) /* DMA1 Base Addresses                    */
#define RCC_BASE_ADDR                ( DMA1_BASE_ADDR   + (0x00001000UL) ) /* RCC Base Addresses                     */
#define FLASH_MEM_INTRFC_BASE_ADDR   ( DMA1_BASE_ADDR   + (0x00002000UL) ) /* Flash Memory Interface Base Addresses  */
#define CRC_BASE_ADDR                ( DMA1_BASE_ADDR   + (0x00003000UL) ) /* CRC Base Addresses                     */

#define SYSTICK_BASE_ADDR            (0xE000E010UL)                        /* SysTick Base Addresses                 */
#define NVIC_BASE_ADDR               (0xE000E100UL)                        /* NVIC Base Addresses                    */
#define SPI1_BASE_ADDR               (APB2_BASE_ADDR + (0x00003000UL))     /* SPI1 Base Addresses                    */
#define USART1_BASE_ADDR             (APB2_BASE_ADDR + (0x00003800UL))     /* USART1 Base Addresses                  */

/*
 *
 *  Peripheral Structure Definitions
 *
 */

typedef struct {
   _IO uint32_t CRL;    /*!< GPIO Port configuration register low     Address  Offset = 0x000> */
   _IO uint32_t CRH;    /*!< GPIO Port configuration register high    Address Offset  = 0x004> */
   _IO uint32_t IDR;    /*!< GPIO Port input  data register           Address  Offset = 0x008> */
   _IO uint32_t ODR;    /*!< GPIO Port output data register           Address  Offset = 0x00C> */
   _IO uint32_t BSRR;   /*!< GPIO Port bit set/reset register         Address  Offset = 0x010> */
   _IO uint32_t BRR;    /*!< GPIO Port bit reset register             Address  Offset = 0x014> */
   _IO uint32_t LCKR;   /*!< GPIO Port configuration lock register    Address  Offset = 0x018> */
}GPIO_TypeDef_t;


#define    GPIOA      ((GPIO_TypeDef_t *)(GPIOA_BASE_ADDR))
#define    GPIOB      ((GPIO_TypeDef_t *)(GPIOB_BASE_ADDR))
#define    GPIOC      ((GPIO_TypeDef_t *)(GPIOC_BASE_ADDR))
#define    GPIOD      ((GPIO_TypeDef_t *)(GPIOD_BASE_ADDR))

typedef struct {
	_IO uint32_t CR;          /*!< RCC Clock control register            Address  Offset = 0x000> */
	_IO uint32_t CFGR;        /*!< RCC Clock configuration register      Address  Offset = 0x004> */
	_IO uint32_t CIR;         /*!< RCC Clock interrupt register          Address  Offset = 0x008> */
	_IO uint32_t APB2RSTR;    /*!< APB2 peripheral reset register        Address  Offset = 0x00C> */
	_IO uint32_t APB1RSTR;    /*!< APB1 peripheral reset register        Address  Offset = 0x010> */
	_IO uint32_t AHBENR;      /*!< AHB  Peripheral Clock enable register Address  Offset = 0x014> */
	_IO uint32_t APB2ENR;     /*!< APB2 peripheral clock enable register Address  Offset = 0x018> */
	_IO uint32_t APB1ENR;     /*!< APB1 peripheral clock enable register Address  Offset = 0x01C> */
	_IO uint32_t BDCR;        /*!< Backup domain control register        Address  Offset = 0x020> */
	_IO uint32_t CSR;         /*!< Control/status register               Address  Offset = 0x024> */
	_IO uint32_t AHBRSTR;     /*!< AHB peripheral clock reset register   Address  Offset = 0x028> */
	_IO uint32_t CFGR2;       /*!< Clock configuration register2         Address  Offset = 0x02C> */
}RCC_TypeDef_t;


#define RCC                       ((RCC_TypeDef_t *)(RCC_BASE_ADDR))

/* RCC_APB2ENR Bit Definitions (RM0008 Section 7.3.7) */
#define RCC_APB2ENR_AFIOEN_Pos    (0U)
#define RCC_APB2ENR_AFIOEN_Msk    (0x1UL << RCC_APB2ENR_AFIOEN_Pos)
#define RCC_APB2ENR_AFIOEN        RCC_APB2ENR_AFIOEN_Msk

#define RCC_APB2ENR_IOPAEN_Pos    (2U)
#define RCC_APB2ENR_IOPAEN_Msk    (0x1UL << RCC_APB2ENR_IOPAEN_Pos)
#define RCC_APB2ENR_IOPAEN        RCC_APB2ENR_IOPAEN_Msk

#define RCC_APB2ENR_IOPBEN_Pos    (3U)
#define RCC_APB2ENR_IOPBEN_Msk    (0x1UL << RCC_APB2ENR_IOPBEN_Pos)
#define RCC_APB2ENR_IOPBEN        RCC_APB2ENR_IOPBEN_Msk

#define RCC_APB2ENR_IOPCEN_Pos    (4U)
#define RCC_APB2ENR_IOPCEN_Msk    (0x1UL << RCC_APB2ENR_IOPCEN_Pos)
#define RCC_APB2ENR_IOPCEN        RCC_APB2ENR_IOPCEN_Msk

#define RCC_APB2ENR_IOPDEN_Pos    (5U)
#define RCC_APB2ENR_IOPDEN_Msk    (0x1UL << RCC_APB2ENR_IOPDEN_Pos)
#define RCC_APB2ENR_IOPDEN        RCC_APB2ENR_IOPDEN_Msk


#include "rcc.h"
#endif /* STM32F103XX_H_ */
