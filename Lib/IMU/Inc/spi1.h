/*!
    @file   spi1.h
    @brief  Configure the SPI1 peripheral to run at 9MHz in master mode

    --SPI PINOUT--
    SPI1_NSS  -> PA4 (SW controlled)
    SPI1_SCK  -> PA5
    SPI1_MISO -> PA6
    SPI1_MOSI -> PA7

    The pins are controlled by the hardware except for NSS (pin PA4).

    This is because we want to be able to send variable-length data frames
    with the NSS only held low during the transaction, so we control the NSS
    pin via software.

    The SPI transactions are done using DMA (LPDMA1) to ensure a continuous
    data stream and the fastest transaction.

    NOTE: The SPI is only enabled for the duration of a transaction because
    the transfer size (TSIZE) can only be loaded while it's disabled. The
    AFCNTR bit keeps the SPI in control of its pins while it's disabled, so
    SCK stays at its idle (CPOL) level between transactions instead of
    floating and glitching when the SPI is re-enabled.
*/
#ifndef SPI1_H
#define SPI1_H

#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************
-- FUNCTIONS --
***********************************************************************/

void spi1_init(
    uint8_t polarity,
    uint8_t phase,
    uint8_t baud_rate
);

void spi1_transact_data(
    uint8_t tx_buf[],
    volatile uint8_t rx_buf[],
    uint32_t num_bytes
);

#ifdef __cplusplus
}
#endif

#endif