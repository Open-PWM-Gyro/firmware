/*!
    @file   main.c
    @brief  Program entry point

    SystemInit() (FPU enable + vector table) runs from the reset handler before
    main. Everything else is set up here and the application code lives in the
    App library.
*/
#include "app.h"
#include "clock.h"
#include "systick.h"

int main(void) {
    clock_init();
    systick_init();
    app_config();

    while (1) {
        app_loop();
    }
}
