/*
 * rcc.h
 *
 *  Created on: 18 Ara 2026
 *
 */

#ifndef INC_RCC_H_
#define INC_RCC_H_

#include "stm32f103xx.h"


/*
 *
 *
 *  RCC APB2 Peripherals Clock Control Macro Definitions
 *
 * */
#define RCC_AFIO_CLK_ENABLE()        do{ uint32_t tempValue = 0U; \
                                         SET_BIT(RCC->APB2ENR, RCC_APB2ENR_AFIOEN); \
                                         tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_AFIOEN); \
                                         UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOA_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
                                         SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPAEN); \
                                         tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPAEN); \
                                         UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOB_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
                                         SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPBEN); \
                                         tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPBEN); \
                                         UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOC_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
                                         SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPCEN); \
                                         tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPCEN); \
                                         UNUSED(tempValue); \
                                     }while(0)

#define RCC_GPIOD_CLK_ENABLE()       do{ uint32_t tempValue = 0U; \
                                         SET_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPDEN); \
                                         tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_IOPDEN); \
                                         UNUSED(tempValue); \
                                     }while(0)

#define RCC_AFIO_CLK_DISABLE()        CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_AFIOEN);
#define RCC_GPIOA_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPAEN);
#define RCC_GPIOB_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPBEN);
#define RCC_GPIOC_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPCEN);
#define RCC_GPIOD_CLK_DISABLE()       CLEAR_BIT(RCC->APB2ENR ,  RCC_APB2ENR_IOPDEN);

/*
 *
 *  RCC System Clock Configuration Function Prototypes
 *
 */
void RCC_SystemClock_72MHz(void);

#endif /* INC_RCC_H_ */
