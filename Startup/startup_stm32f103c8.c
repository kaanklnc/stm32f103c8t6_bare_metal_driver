/*
 * startup_stm32f103c8.c
 * Minimal pure bare-metal startup and vector table for STM32F103C8T6 (Medium-Density).
 * Vector table order matches RM0008 Rev 21, Section 10.1.2, Table 63 (pp. 204-206):
 *   - 16 Cortex-M3 core exceptions (0x0000 - 0x003C)
 *   - 43 STM32F103C8T6 external IRQs (IRQ 0 WWDG .. IRQ 42 USBWakeUp, 0x0040 - 0x00E8)
 * No CMSIS, no HAL, no vendor startup code.
 */

#include <stdint.h>

/* 1. Linker script (stm32f103c8.ld) tarafından üretilen adres etiketleri */
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/*
 * 2. Zayıf (weak) kesme bildirimleri:
 * Başka bir .c dosyasında aynı isimle ISR yazılmazsa Default_Handler'a bağlanır.
 * Örn. mcu/Src/tim.c içinde void TIM2_IRQHandler(void) yazıldığında otomatik olarak o kullanılır.
 */
#define WEAK_DEFAULT __attribute__((weak, alias("Default_Handler")))

/* Cortex-M3 Core Exceptions */
void NMI_Handler(void)                  WEAK_DEFAULT;
void HardFault_Handler(void)            WEAK_DEFAULT;
void MemManage_Handler(void)            WEAK_DEFAULT;
void BusFault_Handler(void)             WEAK_DEFAULT;
void UsageFault_Handler(void)           WEAK_DEFAULT;
void SVC_Handler(void)                  WEAK_DEFAULT;
void DebugMon_Handler(void)             WEAK_DEFAULT;
void PendSV_Handler(void)               WEAK_DEFAULT;
void SysTick_Handler(void)              WEAK_DEFAULT;

/* STM32F103C8T6 Medium-Density External IRQs (RM0008 Table 63, IRQ 0..42) */
void WWDG_IRQHandler(void)              WEAK_DEFAULT; /* IRQ  0 */
void PVD_IRQHandler(void)               WEAK_DEFAULT; /* IRQ  1 */
void TAMPER_IRQHandler(void)            WEAK_DEFAULT; /* IRQ  2 */
void RTC_IRQHandler(void)               WEAK_DEFAULT; /* IRQ  3 */
void FLASH_IRQHandler(void)             WEAK_DEFAULT; /* IRQ  4 */
void RCC_IRQHandler(void)               WEAK_DEFAULT; /* IRQ  5 */
void EXTI0_IRQHandler(void)             WEAK_DEFAULT; /* IRQ  6 */
void EXTI1_IRQHandler(void)             WEAK_DEFAULT; /* IRQ  7 */
void EXTI2_IRQHandler(void)             WEAK_DEFAULT; /* IRQ  8 */
void EXTI3_IRQHandler(void)             WEAK_DEFAULT; /* IRQ  9 */
void EXTI4_IRQHandler(void)             WEAK_DEFAULT; /* IRQ 10 */
void DMA1_Channel1_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 11 */
void DMA1_Channel2_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 12 */
void DMA1_Channel3_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 13 */
void DMA1_Channel4_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 14 */
void DMA1_Channel5_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 15 */
void DMA1_Channel6_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 16 */
void DMA1_Channel7_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 17 */
void ADC1_2_IRQHandler(void)            WEAK_DEFAULT; /* IRQ 18 */
void USB_HP_CAN_TX_IRQHandler(void)     WEAK_DEFAULT; /* IRQ 19 */
void USB_LP_CAN_RX0_IRQHandler(void)    WEAK_DEFAULT; /* IRQ 20 */
void CAN_RX1_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 21 */
void CAN_SCE_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 22 */
void EXTI9_5_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 23 */
void TIM1_BRK_IRQHandler(void)          WEAK_DEFAULT; /* IRQ 24 */
void TIM1_UP_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 25 */
void TIM1_TRG_COM_IRQHandler(void)      WEAK_DEFAULT; /* IRQ 26 */
void TIM1_CC_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 27 */
void TIM2_IRQHandler(void)              WEAK_DEFAULT; /* IRQ 28 */
void TIM3_IRQHandler(void)              WEAK_DEFAULT; /* IRQ 29 */
void TIM4_IRQHandler(void)              WEAK_DEFAULT; /* IRQ 30 */
void I2C1_EV_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 31 */
void I2C1_ER_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 32 */
void I2C2_EV_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 33 */
void I2C2_ER_IRQHandler(void)           WEAK_DEFAULT; /* IRQ 34 */
void SPI1_IRQHandler(void)              WEAK_DEFAULT; /* IRQ 35 */
void SPI2_IRQHandler(void)              WEAK_DEFAULT; /* IRQ 36 */
void USART1_IRQHandler(void)            WEAK_DEFAULT; /* IRQ 37 */
void USART2_IRQHandler(void)            WEAK_DEFAULT; /* IRQ 38 */
void USART3_IRQHandler(void)            WEAK_DEFAULT; /* IRQ 39 */
void EXTI15_10_IRQHandler(void)         WEAK_DEFAULT; /* IRQ 40 */
void RTCAlarm_IRQHandler(void)          WEAK_DEFAULT; /* IRQ 41 */
void USBWakeUp_IRQHandler(void)         WEAK_DEFAULT; /* IRQ 42 */

/*
 * 3. Vektör Tablosu (Flash 0x08000000'dan itibaren .isr_vector bölümüne yerleşir).
 * const olması zorunlu: Flash salt-okunur (R) olduğu için GCC RWX uyarısını önler.
 */
__attribute__((section(".isr_vector"), used))
const uint32_t g_vector_table[59] = {
    (uint32_t)&_estack,                 /* 0x0000: Initial Stack Pointer (MSP) */
    (uint32_t)Reset_Handler,            /* 0x0004: Reset                       */
    (uint32_t)NMI_Handler,              /* 0x0008: NMI                         */
    (uint32_t)HardFault_Handler,        /* 0x000C: HardFault                   */
    (uint32_t)MemManage_Handler,        /* 0x0010: MemManage                   */
    (uint32_t)BusFault_Handler,         /* 0x0014: BusFault                    */
    (uint32_t)UsageFault_Handler,       /* 0x0018: UsageFault                  */
    0U,                                 /* 0x001C: Reserved                    */
    0U,                                 /* 0x0020: Reserved                    */
    0U,                                 /* 0x0024: Reserved                    */
    0U,                                 /* 0x0028: Reserved                    */
    (uint32_t)SVC_Handler,              /* 0x002C: SVCall                      */
    (uint32_t)DebugMon_Handler,         /* 0x0030: Debug Monitor               */
    0U,                                 /* 0x0034: Reserved                    */
    (uint32_t)PendSV_Handler,           /* 0x0038: PendSV                      */
    (uint32_t)SysTick_Handler,          /* 0x003C: SysTick                     */

    /* External Interrupts (IRQ 0..42) */
    (uint32_t)WWDG_IRQHandler,          /* 0x0040: IRQ  0 */
    (uint32_t)PVD_IRQHandler,           /* 0x0044: IRQ  1 */
    (uint32_t)TAMPER_IRQHandler,        /* 0x0048: IRQ  2 */
    (uint32_t)RTC_IRQHandler,           /* 0x004C: IRQ  3 */
    (uint32_t)FLASH_IRQHandler,         /* 0x0050: IRQ  4 */
    (uint32_t)RCC_IRQHandler,           /* 0x0054: IRQ  5 */
    (uint32_t)EXTI0_IRQHandler,         /* 0x0058: IRQ  6 */
    (uint32_t)EXTI1_IRQHandler,         /* 0x005C: IRQ  7 */
    (uint32_t)EXTI2_IRQHandler,         /* 0x0060: IRQ  8 */
    (uint32_t)EXTI3_IRQHandler,         /* 0x0064: IRQ  9 */
    (uint32_t)EXTI4_IRQHandler,         /* 0x0068: IRQ 10 */
    (uint32_t)DMA1_Channel1_IRQHandler, /* 0x006C: IRQ 11 */
    (uint32_t)DMA1_Channel2_IRQHandler, /* 0x0070: IRQ 12 */
    (uint32_t)DMA1_Channel3_IRQHandler, /* 0x0074: IRQ 13 */
    (uint32_t)DMA1_Channel4_IRQHandler, /* 0x0078: IRQ 14 */
    (uint32_t)DMA1_Channel5_IRQHandler, /* 0x007C: IRQ 15 */
    (uint32_t)DMA1_Channel6_IRQHandler, /* 0x0080: IRQ 16 */
    (uint32_t)DMA1_Channel7_IRQHandler, /* 0x0084: IRQ 17 */
    (uint32_t)ADC1_2_IRQHandler,        /* 0x0088: IRQ 18 */
    (uint32_t)USB_HP_CAN_TX_IRQHandler, /* 0x008C: IRQ 19 */
    (uint32_t)USB_LP_CAN_RX0_IRQHandler,/* 0x0090: IRQ 20 */
    (uint32_t)CAN_RX1_IRQHandler,       /* 0x0094: IRQ 21 */
    (uint32_t)CAN_SCE_IRQHandler,       /* 0x0098: IRQ 22 */
    (uint32_t)EXTI9_5_IRQHandler,       /* 0x009C: IRQ 23 */
    (uint32_t)TIM1_BRK_IRQHandler,      /* 0x00A0: IRQ 24 */
    (uint32_t)TIM1_UP_IRQHandler,       /* 0x00A4: IRQ 25 */
    (uint32_t)TIM1_TRG_COM_IRQHandler,  /* 0x00A8: IRQ 26 */
    (uint32_t)TIM1_CC_IRQHandler,       /* 0x00AC: IRQ 27 */
    (uint32_t)TIM2_IRQHandler,          /* 0x00B0: IRQ 28 */
    (uint32_t)TIM3_IRQHandler,          /* 0x00B4: IRQ 29 */
    (uint32_t)TIM4_IRQHandler,          /* 0x00B8: IRQ 30 */
    (uint32_t)I2C1_EV_IRQHandler,       /* 0x00BC: IRQ 31 */
    (uint32_t)I2C1_ER_IRQHandler,       /* 0x00C0: IRQ 32 */
    (uint32_t)I2C2_EV_IRQHandler,       /* 0x00C4: IRQ 33 */
    (uint32_t)I2C2_ER_IRQHandler,       /* 0x00C8: IRQ 34 */
    (uint32_t)SPI1_IRQHandler,          /* 0x00CC: IRQ 35 */
    (uint32_t)SPI2_IRQHandler,          /* 0x00D0: IRQ 36 */
    (uint32_t)USART1_IRQHandler,        /* 0x00D4: IRQ 37 */
    (uint32_t)USART2_IRQHandler,        /* 0x00D8: IRQ 38 */
    (uint32_t)USART3_IRQHandler,        /* 0x00DC: IRQ 39 */
    (uint32_t)EXTI15_10_IRQHandler,     /* 0x00E0: IRQ 40 */
    (uint32_t)RTCAlarm_IRQHandler,      /* 0x00E4: IRQ 41 */
    (uint32_t)USBWakeUp_IRQHandler      /* 0x00E8: IRQ 42 */
};

/* 4. Reset anında çalışan ilk fonksiyon */
void Reset_Handler(void)
{
    const uint32_t *src = &_sidata;
    volatile uint32_t *dst = &_sdata;

    /* İlk değeri olan global/static değişkenleri (.data) Flash'tan RAM'e kopyala */
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* İlk değeri 0 olan global/static değişkenleri (.bss) RAM'de sıfırla */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0U;
    }

    /* Uygulamanın ana giriş fonksiyonuna atla */
    (void)main();

    /* main() normalde hiç dönmez; dönerse işlemciyi güvenle burada tut */
    while (1) {
    }
}

/* 5. Tanımlanmamış herhangi bir kesme gelirse debugger'da yakalamak için tuzak */
void Default_Handler(void)
{
    while (1) {
    }
}
