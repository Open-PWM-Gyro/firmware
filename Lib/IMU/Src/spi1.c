#include "spi1.h"
#include "hw_config.h"
#include <stdint.h>

/*
    GPIO configuration
*/
#define SPI_NSS_ENABLE          GPIO_BSRR_BR4
#define SPI_NSS_DISABLE         GPIO_BSRR_BS4
/*
    SPI configuration
*/
#define SPI_DSIZE_8BIT          (0x7UL << SPI_CFG1_DSIZE_Pos)
/*
    DMA configuration
*/
#define DMA_PL_SPI1_TX          (SPI1_TX_DMA_PRIORITY << DMA_CCR_PRIO_Pos)
#define DMA_PL_SPI1_RX          (SPI1_RX_DMA_PRIORITY << DMA_CCR_PRIO_Pos)

#define DMA_REQSEL_SPI1_TX      (SPI1_TX_DMA_REQUEST << DMA_CTR2_REQSEL_Pos)
#define DMA_REQSEL_SPI1_RX      (SPI1_RX_DMA_REQUEST << DMA_CTR2_REQSEL_Pos)

volatile uint8_t tx_dma_transfer_complete = 0;
volatile uint8_t rx_dma_transfer_complete = 0;

/***********************************************************************
-- PRIVATE FUNCTIONS --
***********************************************************************/

/*!
    @brief Configure GPIO pins PA4-PA7 for use by the SPI1 peripheral
    @details Pins PA5-PA7 are controlled directly by the hardware but pin PA4
    (chip select) is controlled by the software so it can stay low for a whole
    variable-length transaction
*/
static void configure_pins(void) {
    /* Set alternate function for PA5-PA7 as SPI1 pins */
    SET_BIT(
        GPIOA->AFR[0],
        GPIO_PA5_AF_SPI1_SCK |
        GPIO_PA6_AF_SPI1_MISO |
        GPIO_PA7_AF_SPI1_MOSI
    );

    /* Set SCK, MOSI, and MISO pins in alternate function mode and the chip
        select pin as general-purpose output to be controlled by software */
    MODIFY_REG(
        GPIOA->MODER,
        GPIO_MODER_MODE4 |
        GPIO_MODER_MODE5 |
        GPIO_MODER_MODE6 |
        GPIO_MODER_MODE7,
        GPIO_PA4_GPO_MODE |
        GPIO_PA5_AF_MODE |
        GPIO_PA6_AF_MODE |
        GPIO_PA7_AF_MODE
    );

    /* Set SCK and MOSI output speeds as medium speed */
    SET_BIT(
        GPIOA->OSPEEDR,
        GPIO_PA5_OSPEEDR_MS |
        GPIO_PA7_OSPEEDR_MS
    );

    /* SPI NSS pin is active-low so initialize it high */
    SET_BIT(GPIOA->BSRR, SPI_NSS_DISABLE);
}

/*!
    @brief Configure the SPI1 peripheral in master mode
    @details CFG1 and CFG2 can only be written while the SPI is disabled, so
    everything is configured here and the SPI is only enabled for the duration
    of each transaction (see spi1_transact_data)
*/
static void configure_spi1(uint8_t polarity, uint8_t phase, uint8_t baud_rate) {
    /* Determine CFG register bits */
    const uint32_t CPOL = (polarity & 0x1) << SPI_CFG2_CPOL_Pos;
    const uint32_t CPHA = (phase & 0x1) << SPI_CFG2_CPHA_Pos;
    const uint32_t MBR_VAL = (baud_rate & 0x7) << SPI_CFG1_MBR_Pos;

    /* Configure SPI_CFG1 register */
    WRITE_REG(
        SPI1->CFG1,
        MBR_VAL |           /* Set baud rate (SPI kernel clock / 2^(MBR+1)) */
        SPI_DSIZE_8BIT      /* 8-bit data frames, FIFO threshold of 1 frame */
    );

    /* Configure SPI_CFG2 register */
    WRITE_REG(
        SPI1->CFG2,
        SPI_CFG2_AFCNTR |   /* Keep driving SCK/MOSI while the SPI is disabled
                                so SCK idles at the CPOL level between
                                transactions */
        SPI_CFG2_SSM |      /* Chip select is controlled by software */
        SPI_CFG2_MASTER |   /* Set SPI in master mode */
        CPOL |              /* Configure polarity */
        CPHA                /* Configure phase */
    );

    /*
        With software slave management the internal SS level comes from SSI. It
        has to be high in master mode or the SPI raises a mode fault
    */
    SET_BIT(SPI1->CR1, SPI_CR1_SSI);
}

/*!
    @brief Configure the LPDMA1 channels to enable SPI transactions through DMA
*/
static void configure_dma(void) {
    /*
        Configure SPI1 TX/RX DMA channels

        - Byte-wide transfers on both sides, incrementing only the memory side
        - Route the SPI1 TX/RX request directly with REQSEL (no DMAMUX here)
        - Set the fixed peripheral data register address

        The memory address and block size are written at the start of every SPI
        transaction, right before the channel is enabled.
    */
    WRITE_REG(SPI1_TX_DMA_CHANNEL->CTR1, DMA_CTR1_SINC);
    WRITE_REG(SPI1_TX_DMA_CHANNEL->CTR2, DMA_REQSEL_SPI1_TX);
    WRITE_REG(SPI1_TX_DMA_CHANNEL->CDAR, (uint32_t) &SPI1->TXDR);
    WRITE_REG(
        SPI1_TX_DMA_CHANNEL->CCR,
        DMA_PL_SPI1_TX |    /* Set the DMA channel priority level */
        DMA_CCR_TCIE        /* Enable the transfer complete interrupt */
    );

    WRITE_REG(SPI1_RX_DMA_CHANNEL->CTR1, DMA_CTR1_DINC);
    WRITE_REG(SPI1_RX_DMA_CHANNEL->CTR2, DMA_REQSEL_SPI1_RX);
    WRITE_REG(SPI1_RX_DMA_CHANNEL->CSAR, (uint32_t) &SPI1->RXDR);
    WRITE_REG(
        SPI1_RX_DMA_CHANNEL->CCR,
        DMA_PL_SPI1_RX |    /* Set the DMA channel priority level */
        DMA_CCR_TCIE        /* Enable the transfer complete interrupt */
    );
}

/***********************************************************************
-- PUBLIC FUNCTIONS --
***********************************************************************/

/*!
    @brief Initialize the SPI1 peripheral and DMA interrupts
*/
void spi1_init(uint8_t polarity, uint8_t phase, uint8_t baud_rate) {
    configure_pins();
    configure_spi1(polarity, phase, baud_rate);
    configure_dma();

    NVIC_SetPriority(SPI1_TX_DMA_IRQn, SPI1_TX_DMA_IRQ_PRIORITY);
    NVIC_EnableIRQ(SPI1_TX_DMA_IRQn);

    NVIC_SetPriority(SPI1_RX_DMA_IRQn, SPI1_RX_DMA_IRQ_PRIORITY);
    NVIC_EnableIRQ(SPI1_RX_DMA_IRQn);
}

/*!
    @brief Send data in tx_buf and receive data in rx_buf using DMA
    @param tx_buf Transmit data buffer
    @param rx_buf Receive data buffer
    @param num_bytes Number of bytes to be sent/received (max 65535)
    @details The DMA is used to transmit/receive data to/from the SPI1
    peripheral. This ensures that the data will be a continuous stream and the
    transaction will complete as fast as possible.

    The transfer size is loaded into the SPI so the hardware flags the end of
    the transaction (EOT) once the last frame has been clocked out.

    This function will block the processor until the transaction is
    completed.
*/
void spi1_transact_data(
    uint8_t tx_buf[],
    volatile uint8_t rx_buf[],
    uint32_t num_bytes
) {
    /*
        Configure the DMA channels and the SPI transfer size

        TSIZE can only be written while the SPI is disabled, which it is
        between transactions.
    */
    WRITE_REG(SPI1_TX_DMA_CHANNEL->CSAR, (uint32_t) tx_buf);
    WRITE_REG(SPI1_TX_DMA_CHANNEL->CBR1, num_bytes & DMA_CBR1_BNDT_Msk);

    WRITE_REG(SPI1_RX_DMA_CHANNEL->CDAR, (uint32_t) rx_buf);
    WRITE_REG(SPI1_RX_DMA_CHANNEL->CBR1, num_bytes & DMA_CBR1_BNDT_Msk);

    MODIFY_REG(SPI1->CR2, SPI_CR2_TSIZE_Msk, num_bytes & SPI_CR2_TSIZE_Msk);

    /* Enable chip-select */
    SET_BIT(GPIOA->BSRR, SPI_NSS_ENABLE);

    /* Reset DMA transfer status flags */
    tx_dma_transfer_complete = 0;
    rx_dma_transfer_complete = 0;

    /*
        Enable SPI DMA and start the transaction

        The reference manual gives an order of operations for starting SPI
        communication using DMA:
            1. Set the RXDMAEN bit in the SPI_CFG1 register
            2. Enable the SPI1 TX and RX DMA channels
            3. Set the TXDMAEN bit in the SPI_CFG1 register
            4. Enable the SPI and then start the master transfer
    */
    SET_BIT(SPI1->CFG1, SPI_CFG1_RXDMAEN);
    SET_BIT(SPI1_RX_DMA_CHANNEL->CCR, DMA_CCR_EN);
    SET_BIT(SPI1_TX_DMA_CHANNEL->CCR, DMA_CCR_EN);
    SET_BIT(SPI1->CFG1, SPI_CFG1_TXDMAEN);
    SET_BIT(SPI1->CR1, SPI_CR1_SPE);
    SET_BIT(SPI1->CR1, SPI_CR1_CSTART);

    /* Wait for both DMA channels and the SPI transaction to finish */
    while (!tx_dma_transfer_complete || !rx_dma_transfer_complete);
    while (!READ_BIT(SPI1->SR, SPI_SR_EOT));

    /* Clear the end of transfer flags and disable the SPI */
    WRITE_REG(SPI1->IFCR, SPI_IFCR_EOTC | SPI_IFCR_TXTFC);
    CLEAR_BIT(SPI1->CR1, SPI_CR1_SPE);

    /* Disable SPI DMA requests (only writable while the SPI is disabled) */
    CLEAR_BIT(
        SPI1->CFG1,
        SPI_CFG1_TXDMAEN |
        SPI_CFG1_RXDMAEN
    );

    /* Disable chip-select */
    SET_BIT(GPIOA->BSRR, SPI_NSS_DISABLE);
}

/***********************************************************************
-- INTERRUPT HANDLERS --
***********************************************************************/

/*!
    @brief Set TX buffer transfer complete flag when the SPI1 TX DMA channel
    completes the transfer
    @details The channel disables itself once the block has been transferred
*/
void SPI1_TX_DMA_IRQ(void) {
    if (SPI1_TX_DMA_CHANNEL->CSR & DMA_CSR_TCF) {
        tx_dma_transfer_complete = 1;
        WRITE_REG(SPI1_TX_DMA_CHANNEL->CFCR, DMA_CFCR_TCF);
    }
}

/*!
    @brief Set RX buffer transfer complete flag when the SPI1 RX DMA channel
    completes the transfer
    @details The channel disables itself once the block has been transferred
*/
void SPI1_RX_DMA_IRQ(void) {
    if (SPI1_RX_DMA_CHANNEL->CSR & DMA_CSR_TCF) {
        rx_dma_transfer_complete = 1;
        WRITE_REG(SPI1_RX_DMA_CHANNEL->CFCR, DMA_CFCR_TCF);
    }
}
