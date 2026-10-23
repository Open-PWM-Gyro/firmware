/*!
    @file   app.h
    @brief  Main user code implementation

    The actual application code lives here and the config() and loop()
    functions are called from main.c once the clocks and SysTick are running

    (Rev 1 kept this split so CubeMX could regenerate main.c. Rev 2 no longer
    uses CubeMX but the split keeps main.c minimal)
*/
#ifndef APP_H
#define APP_H

#ifdef __cplusplus
extern "C" {
#endif

void app_config(void);
void app_loop(void);

#ifdef __cplusplus
}
#endif

#endif