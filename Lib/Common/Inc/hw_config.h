/*!
    @file   hw_config.h
    @brief  Definitions and constants for the hardware/peripherals

    Target: STM32C551KCU6 (UFQFPN32) on the Rev 2 board
*/
#ifndef HW_CONFIG_H
#define HW_CONFIG_H

#include "stm32c5xx.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/*
    Register access macros

    The STM32C5 CMSIS headers prefix these with STM32_ so alias them to the
    names used throughout this firmware
*/
#ifndef SET_BIT
#define SET_BIT(REG, BIT)                   STM32_SET_BIT(REG, BIT)
#define CLEAR_BIT(REG, BIT)                 STM32_CLEAR_BIT(REG, BIT)
#define READ_BIT(REG, BIT)                  STM32_READ_BIT(REG, BIT)
#define WRITE_REG(REG, VAL)                 STM32_WRITE_REG(REG, VAL)
#define READ_REG(REG)                       STM32_READ_REG(REG)
#define MODIFY_REG(REG, CLEARMASK, SETMASK) STM32_MODIFY_REG(REG, CLEARMASK, SETMASK)
#endif

/*
    System Configuration
*/
#define MAX_RX_CHANNELS         16
#define NUM_OUTPUT_CHANNELS     6

/*
    Clock Configuration

    SYSCLK runs directly from the 144MHz HSI (HSIS) and all bus prescalers are
    1, so every peripheral used here is clocked at 144MHz
*/
#define SYSCLK_FREQ             144000000UL
#define PCLK_FREQ               SYSCLK_FREQ

/*
    GPIO Configuration

    All the peripheral pins and their configurations are defined here
*/
/* Receiver UART (single wire on PB6) */
#define GPIO_PB6_AF_USART1_TX   (0x7UL << GPIO_AFRL_AFSEL6_Pos)

#define GPIO_PB6_AF_MODE        (0x2UL << GPIO_MODER_MODE6_Pos)

/* IMU SPI */
#define GPIO_PA5_AF_SPI1_SCK    (0x5UL << GPIO_AFRL_AFSEL5_Pos)
#define GPIO_PA6_AF_SPI1_MISO   (0x5UL << GPIO_AFRL_AFSEL6_Pos)
#define GPIO_PA7_AF_SPI1_MOSI   (0x5UL << GPIO_AFRL_AFSEL7_Pos)

#define GPIO_PA4_GPO_MODE       (0x1UL << GPIO_MODER_MODE4_Pos)
#define GPIO_PA5_AF_MODE        (0x2UL << GPIO_MODER_MODE5_Pos)
#define GPIO_PA6_AF_MODE        (0x2UL << GPIO_MODER_MODE6_Pos)
#define GPIO_PA7_AF_MODE        (0x2UL << GPIO_MODER_MODE7_Pos)

#define GPIO_PA5_OSPEEDR_MS     (0x1UL << GPIO_OSPEEDR_OSPEED5_Pos)
#define GPIO_PA7_OSPEEDR_MS     (0x1UL << GPIO_OSPEEDR_OSPEED7_Pos)

/* IMU INT1 */
#define GPIO_PB0_INPUT_MODE     (0x0UL << GPIO_MODER_MODE0_Pos)

/* PWM outputs */
#define GPIO_PA0_AF_TIM2_CH1    (0x1UL << GPIO_AFRL_AFSEL0_Pos)
#define GPIO_PA1_AF_TIM2_CH2    (0x1UL << GPIO_AFRL_AFSEL1_Pos)
#define GPIO_PA2_AF_TIM2_CH3    (0x1UL << GPIO_AFRL_AFSEL2_Pos)
#define GPIO_PA3_AF_TIM2_CH4    (0x1UL << GPIO_AFRL_AFSEL3_Pos)
#define GPIO_PB4_AF_TIM5_CH1    (0x2UL << GPIO_AFRL_AFSEL4_Pos)
#define GPIO_PB5_AF_TIM5_CH2    (0x2UL << GPIO_AFRL_AFSEL5_Pos)

#define GPIO_PA0_AF_MODE        (0x2UL << GPIO_MODER_MODE0_Pos)
#define GPIO_PA1_AF_MODE        (0x2UL << GPIO_MODER_MODE1_Pos)
#define GPIO_PA2_AF_MODE        (0x2UL << GPIO_MODER_MODE2_Pos)
#define GPIO_PA3_AF_MODE        (0x2UL << GPIO_MODER_MODE3_Pos)
#define GPIO_PB4_AF_MODE        (0x2UL << GPIO_MODER_MODE4_Pos)
#define GPIO_PB5_AF_MODE        (0x2UL << GPIO_MODER_MODE5_Pos)

/*
    Status LEDs (active-low)

    PA8 and PA9 can also be driven by TIM1 CH1/CH2 (AF1) for PWM dimming
*/
#define GPIO_PA8_GPO_MODE       (0x1UL << GPIO_MODER_MODE8_Pos)
#define GPIO_PA8_BR             (0x1UL << GPIO_BSRR_BR8_Pos)
#define GPIO_PA8_BS             (0x1UL << GPIO_BSRR_BS8_Pos)

#define GPIO_PA9_GPO_MODE       (0x1UL << GPIO_MODER_MODE9_Pos)
#define GPIO_PA9_BR             (0x1UL << GPIO_BSRR_BR9_Pos)
#define GPIO_PA9_BS             (0x1UL << GPIO_BSRR_BS9_Pos)

/*
    DMA Configuration

    The LPDMA has no DMAMUX. Each channel selects its peripheral request
    directly with the REQSEL field (request IDs from the LPDMA1 request table)
*/
#define SPI1_RX_DMA_CHANNEL         LPDMA1_CH0
#define SPI1_RX_DMA_REQUEST         4U  /* LPDMA1 request: SPI1_RX */
#define SPI1_RX_DMA_PRIORITY        0b11 /* High */

#define SPI1_TX_DMA_CHANNEL         LPDMA1_CH1
#define SPI1_TX_DMA_REQUEST         5U  /* LPDMA1 request: SPI1_TX */
#define SPI1_TX_DMA_PRIORITY        0b01 /* Low priority, mid weight */

/*
    Interrupt Configuration
*/
#define SPI1_RX_DMA_IRQ             LPDMA1_CH0_IRQHandler
#define SPI1_RX_DMA_IRQn            LPDMA1_CH0_IRQn
#define SPI1_RX_DMA_IRQ_PRIORITY    15 /* Lowest priority */

#define SPI1_TX_DMA_IRQ             LPDMA1_CH1_IRQHandler
#define SPI1_TX_DMA_IRQn            LPDMA1_CH1_IRQn
#define SPI1_TX_DMA_IRQ_PRIORITY    15 /* Lowest priority */

#define IMU_INT1_IRQ                EXTI0_IRQHandler
#define IMU_INT1_IRQn               EXTI0_IRQn
#define IMU_INT1_IRQ_PRIORITY       15 /* Lowest priority */

#ifdef __cplusplus
}
#endif

#endif
