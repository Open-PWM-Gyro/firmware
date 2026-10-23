#include "clock.h"
#include "hw_config.h"
#include <stdint.h>

/* Flash configuration for a 144MHz HCLK */
#define FLASH_LATENCY_4WS       (0x4UL << FLASH_ACR_LATENCY_Pos)
#define FLASH_PROGRAM_DELAY_2   (0x2UL << FLASH_ACR_WRHIGHFREQ_Pos)

/* System clock switch values */
#define RCC_SW_HSIS             (0x1UL << RCC_CFGR1_SW_Pos)
#define RCC_SWS_HSIS            (0x1UL << RCC_CFGR1_SWS_Pos)

/* CK48 (USB) kernel clock source */
#define RCC_CK48SEL_HSIDIV3     (0x2UL << RCC_CCIPR2_CK48SEL_Pos)

/***********************************************************************
-- PRIVATE FUNCTIONS --
***********************************************************************/

/*!
    @brief Switch SYSCLK from HSIDIV3 (48MHz reset default) to HSIS (144MHz)
    @details There's no voltage scaling step needed for 144MHz, only the flash
    wait states and programming delay need to be raised before the switch
*/
static void configure_sysclk(void) {
    /* Enable the instruction cache for 0 wait state execution from flash */
    SET_BIT(ICACHE->CR, ICACHE_CR_EN);

    /* Turn on the 144MHz HSI output and wait for it to be ready */
    SET_BIT(RCC->CR1, RCC_CR1_HSISON);
    while (!READ_BIT(RCC->CR1, RCC_CR1_HSISRDY));

    /* Don't divide any of the bus clocks */
    CLEAR_BIT(
        RCC->CFGR2,
        RCC_CFGR2_HPRE_Msk |
        RCC_CFGR2_PPRE1_Msk |
        RCC_CFGR2_PPRE2_Msk |
        RCC_CFGR2_PPRE3_Msk
    );

    /*
        Raise the flash latency BEFORE increasing the clock frequency and make
        sure it has taken effect by reading it back
    */
    MODIFY_REG(
        FLASH->ACR,
        FLASH_ACR_LATENCY_Msk | FLASH_ACR_WRHIGHFREQ_Msk,
        FLASH_LATENCY_4WS | FLASH_PROGRAM_DELAY_2
    );
    while (READ_BIT(FLASH->ACR, FLASH_ACR_LATENCY_Msk) != FLASH_LATENCY_4WS);

    /* Switch SYSCLK to HSIS and wait for the switch to complete */
    MODIFY_REG(RCC->CFGR1, RCC_CFGR1_SW_Msk, RCC_SW_HSIS);
    while (READ_BIT(RCC->CFGR1, RCC_CFGR1_SWS_Msk) != RCC_SWS_HSIS);

    SystemCoreClock = SYSCLK_FREQ;
}

/*!
    @brief Prepare the USB kernel clock and the clock recovery system
    @details The USB peripheral isn't used yet but the clock is set up so a USB
    stack can be dropped in later. HSIDIV3 is already running from reset.

    The CRS syncs to USB SOF by default (SYNCSRC reset value) with a reload
    value of 47999 for a 48MHz clock and a 1kHz SOF. With automatic trimming
    enabled it adjusts HSITRIM whenever SOF packets are received and leaves the
    trim alone otherwise.
*/
static void configure_usb_clock(void) {
    /* Select HSIDIV3 as the USB kernel clock */
    MODIFY_REG(RCC->CCIPR2, RCC_CCIPR2_CK48SEL_Msk, RCC_CK48SEL_HSIDIV3);

    /* Enable the CRS with automatic trimming */
    SET_BIT(RCC->APB1LENR, RCC_APB1LENR_CRSEN);
    while (!READ_BIT(RCC->APB1LENR, RCC_APB1LENR_CRSEN));
    SET_BIT(CRS->CR, CRS_CR_AUTOTRIMEN | CRS_CR_CEN);
}

/***********************************************************************
-- PUBLIC FUNCTIONS --
***********************************************************************/

/*!
    @brief Configure the system clock tree
*/
void clock_init(void) {
    configure_sysclk();
    configure_usb_clock();
}
