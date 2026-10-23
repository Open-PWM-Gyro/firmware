/*!
    @file   debug.h
    @brief  Debug text output over SWO (ITM stimulus port 0)

    PB3 (TRACESWO) is routed to the SWD header, so printf-style debug output
    can be read with any SWO capable probe (e.g. ST-LINK) without needing the
    USB stack. The debugger is responsible for setting up the TPIU and the SWO
    baud rate; if no debugger has enabled the ITM the output is dropped.
*/
#ifndef DEBUG_H
#define DEBUG_H

#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

void debug_init(void);
void debug_write(const uint8_t buf[], uint32_t len);

#ifdef __cplusplus
}
#endif

#endif
