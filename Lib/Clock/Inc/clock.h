/*!
    @file   clock.h
    @brief  Configure the system clock tree

    --CLOCK TREE--
    SYSCLK = HSIS (internal 144MHz RC oscillator, no crystal on the board)
    HCLK = PCLK1 = PCLK2 = PCLK3 = 144MHz
    USB kernel clock = HSIDIV3 (48MHz), trimmed by the CRS from USB SOF

    The HSI is specified to +/-1% over -20C to 130C junction temperature, which
    is plenty for the servo PWM outputs and the receiver UART. USB needs
    +/-0.25%, so the CRS continuously trims the HSI against the 1kHz USB
    start-of-frame packets whenever the board is plugged in.
*/
#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

void clock_init(void);

#ifdef __cplusplus
}
#endif

#endif
