#include "debug.h"
#include "hw_config.h"
#include <stdint.h>

/* ITM stimulus port used for debug text */
#define DEBUG_ITM_PORT 0

/***********************************************************************
-- PUBLIC FUNCTIONS --
***********************************************************************/

/*!
    @brief Route the trace output to the SWO pin
    @details PB3 is already in its TRACESWO alternate function after reset, so
    only the trace pin output needs to be enabled in the DBGMCU
*/
void debug_init(void) {
    SET_BIT(DBGMCU->CR, DBGMCU_CR_TRACE_IOEN | DBGMCU_CR_TRACE_EN);
}

/*!
    @brief Write a buffer to the ITM stimulus port
    @param buf Data to write
    @param len Number of bytes to write
    @details Bytes are dropped if the debugger hasn't enabled the ITM and the
    stimulus port, so this is safe to call without a probe attached
*/
void debug_write(const uint8_t buf[], uint32_t len) {
    if (
        !READ_BIT(ITM->TCR, ITM_TCR_ITMENA_Msk) ||
        !READ_BIT(ITM->TER, 1UL << DEBUG_ITM_PORT)
    ) {
        return;
    }

    for (uint32_t i = 0; i < len; i++) {
        /* Wait for the stimulus port FIFO to have room */
        while (ITM->PORT[DEBUG_ITM_PORT].u32 == 0UL);
        ITM->PORT[DEBUG_ITM_PORT].u8 = buf[i];
    }
}
