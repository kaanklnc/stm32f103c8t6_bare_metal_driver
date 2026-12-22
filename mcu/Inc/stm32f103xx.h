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

typedef struct {
	_IO uint32_t ACR;         /*!< Flash access control register         Address  Offset = 0x000> */
}FLASH_TypeDef_t;

#define FLASH                     ((FLASH_TypeDef_t *)(FLASH_MEM_INTRFC_BASE_ADDR))

#define FLASH_ACR_LATENCY_Pos     (0U)                                     // FLASH ACR register LATENCY Bit Position
#define FLASH_ACR_LATENCY_Msk     (0x7UL << FLASH_ACR_LATENCY_Pos)         // FLASH ACR register LATENCY Bit Mask
#define FLASH_ACR_LATENCY_2WS     (0x2UL << FLASH_ACR_LATENCY_Pos)         // FLASH ACR register 2 Wait States (48 < SYSCLK <= 72 MHz)

#define FLASH_ACR_PRFTBE_Pos      (4U)                                     // FLASH ACR register PRFTBE Bit Position
#define FLASH_ACR_PRFTBE_Msk      (0x1UL << FLASH_ACR_PRFTBE_Pos)          // FLASH ACR register PRFTBE Bit Mask
#define FLASH_ACR_PRFTBE          FLASH_ACR_PRFTBE_Msk                     // FLASH ACR register Prefetch Buffer Enable Macro

#define RCC_CR_HSEON_Pos          (16U)                                    // RCC CR register HSEON Bit Position
#define RCC_CR_HSEON_Msk          (0x1UL << RCC_CR_HSEON_Pos)              // RCC CR register HSEON Bit Mask
#define RCC_CR_HSEON              RCC_CR_HSEON_Msk                         // RCC CR register HSEON Macro

#define RCC_CR_HSERDY_Pos         (17U)                                    // RCC CR register HSERDY Bit Position
#define RCC_CR_HSERDY_Msk         (0x1UL << RCC_CR_HSERDY_Pos)             // RCC CR register HSERDY Bit Mask
#define RCC_CR_HSERDY             RCC_CR_HSERDY_Msk                        // RCC CR register HSERDY Macro

#define RCC_CR_PLLON_Pos          (24U)                                    // RCC CR register PLLON Bit Position
#define RCC_CR_PLLON_Msk          (0x1UL << RCC_CR_PLLON_Pos)              // RCC CR register PLLON Bit Mask
#define RCC_CR_PLLON              RCC_CR_PLLON_Msk                         // RCC CR register PLLON Macro

#define RCC_CR_PLLRDY_Pos         (25U)                                    // RCC CR register PLLRDY Bit Position
#define RCC_CR_PLLRDY_Msk         (0x1UL << RCC_CR_PLLRDY_Pos)             // RCC CR register PLLRDY Bit Mask
#define RCC_CR_PLLRDY             RCC_CR_PLLRDY_Msk                        // RCC CR register PLLRDY Macro

#define RCC_CFGR_SW_Pos           (0U)                                     // RCC CFGR register SW Bit Position
#define RCC_CFGR_SW_Msk           (0x3UL << RCC_CFGR_SW_Pos)               // RCC CFGR register SW Bit Mask
#define RCC_CFGR_SW_PLL           (0x2UL << RCC_CFGR_SW_Pos)               // RCC CFGR register SW PLL Selection

#define RCC_CFGR_SWS_Pos          (2U)                                     // RCC CFGR register SWS Bit Position
#define RCC_CFGR_SWS_Msk          (0x3UL << RCC_CFGR_SWS_Pos)              // RCC CFGR register SWS Bit Mask
#define RCC_CFGR_SWS_PLL          (0x2UL << RCC_CFGR_SWS_Pos)              // RCC CFGR register SWS PLL Status

#define RCC_CFGR_HPRE_Pos         (4U)                                     // RCC CFGR register HPRE Bit Position
#define RCC_CFGR_HPRE_Msk         (0xFUL << RCC_CFGR_HPRE_Pos)             // RCC CFGR register HPRE Bit Mask

#define RCC_CFGR_PPRE1_Pos        (8U)                                     // RCC CFGR register PPRE1 Bit Position
#define RCC_CFGR_PPRE1_Msk        (0x7UL << RCC_CFGR_PPRE1_Pos)            // RCC CFGR register PPRE1 Bit Mask
#define RCC_CFGR_PPRE1_DIV2       (0x4UL << RCC_CFGR_PPRE1_Pos)            // RCC CFGR register APB1 Prescaler /2 (36 MHz)

#define RCC_CFGR_PPRE2_Pos        (11U)                                    // RCC CFGR register PPRE2 Bit Position
#define RCC_CFGR_PPRE2_Msk        (0x7UL << RCC_CFGR_PPRE2_Pos)            // RCC CFGR register PPRE2 Bit Mask

#define RCC_CFGR_ADCPRE_Pos       (14U)                                    // RCC CFGR register ADCPRE Bit Position
#define RCC_CFGR_ADCPRE_Msk       (0x3UL << RCC_CFGR_ADCPRE_Pos)           // RCC CFGR register ADCPRE Bit Mask
#define RCC_CFGR_ADCPRE_DIV6      (0x2UL << RCC_CFGR_ADCPRE_Pos)           // RCC CFGR register ADC Prescaler /6 (12 MHz)

#define RCC_CFGR_PLLSRC_Pos       (16U)                                    // RCC CFGR register PLLSRC Bit Position
#define RCC_CFGR_PLLSRC_Msk       (0x1UL << RCC_CFGR_PLLSRC_Pos)           // RCC CFGR register PLLSRC Bit Mask
#define RCC_CFGR_PLLSRC_HSE       RCC_CFGR_PLLSRC_Msk                      // RCC CFGR register PLLSRC HSE Macro

#define RCC_CFGR_PLLXTPRE_Pos     (17U)                                    // RCC CFGR register PLLXTPRE Bit Position
#define RCC_CFGR_PLLXTPRE_Msk     (0x1UL << RCC_CFGR_PLLXTPRE_Pos)         // RCC CFGR register PLLXTPRE Bit Mask
#define RCC_CFGR_PLLXTPRE         RCC_CFGR_PLLXTPRE_Msk                    // RCC CFGR register PLLXTPRE Macro

#define RCC_CFGR_PLLMUL_Pos       (18U)                                    // RCC CFGR register PLLMUL Bit Position
#define RCC_CFGR_PLLMUL_Msk       (0xFUL << RCC_CFGR_PLLMUL_Pos)           // RCC CFGR register PLLMUL Bit Mask
#define RCC_CFGR_PLLMUL_9         (0x7UL << RCC_CFGR_PLLMUL_Pos)           // RCC CFGR register PLL Multiplier x9 (72 MHz)

#define RCC_APB2ENR_AFIOEN_Pos    (0U)                                     // RCC APB2ENR register AFIOEN Bit Position
#define RCC_APB2ENR_AFIOEN_Msk    (0x1UL << RCC_APB2ENR_AFIOEN_Pos)        // RCC APB2ENR register AFIOEN Bit Mask
#define RCC_APB2ENR_AFIOEN        RCC_APB2ENR_AFIOEN_Msk                   // RCC APB2ENR register AFIOEN Macro

#define RCC_APB2ENR_IOPAEN_Pos    (2U)
#define RCC_APB2ENR_IOPAEN_Msk    (0x1UL << RCC_APB2ENR_IOPAEN_Pos)        // RCC APB2ENR register IOPAEN Bit Position
#define RCC_APB2ENR_IOPAEN        RCC_APB2ENR_IOPAEN_Msk                   // RCC APB2ENR register IOPAEN Bit Mask
                                                                           // RCC APB2ENR register IOPAEN Macro
#define RCC_APB2ENR_IOPBEN_Pos    (3U)
#define RCC_APB2ENR_IOPBEN_Msk    (0x1UL << RCC_APB2ENR_IOPBEN_Pos)        // RCC APB2ENR register IOPBEN Bit Position
#define RCC_APB2ENR_IOPBEN        RCC_APB2ENR_IOPBEN_Msk                   // RCC APB2ENR register IOPBEN Bit Mask
                                                                           // RCC APB2ENR register IOPBEN Macro
#define RCC_APB2ENR_IOPCEN_Pos    (4U)
#define RCC_APB2ENR_IOPCEN_Msk    (0x1UL << RCC_APB2ENR_IOPCEN_Pos)        // RCC APB2ENR register IOPCEN Bit Position
#define RCC_APB2ENR_IOPCEN        RCC_APB2ENR_IOPCEN_Msk                   // RCC APB2ENR register IOPCEN Bit Mask
                                                                           // RCC APB2ENR register IOPCEN Macro

#define RCC_APB2ENR_IOPDEN_Pos    (5U)                                     // RCC APB2ENR register IOPDEN Bit Position
#define RCC_APB2ENR_IOPDEN_Msk    (0x1UL << RCC_APB2ENR_IOPDEN_Pos)        // RCC APB2ENR register IOPDEN Bit Mask
#define RCC_APB2ENR_IOPDEN        RCC_APB2ENR_IOPDEN_Msk                   // RCC APB2ENR register IOPDEN Macro


#include "rcc.h"
#endif /* STM32F103XX_H_ */
