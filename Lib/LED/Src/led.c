#include "led.h"
#include "hw_config.h"
#include <stdint.h>

static uint8_t led_status = 0;

/***********************************************************************
-- PUBLIC FUNCTIONS --
***********************************************************************/

/*!
    @brief Initialize the red status LED
*/
void led_init(void) {
    /* Configure PA8 as GPIO */
    MODIFY_REG(
        GPIOA->MODER,
        GPIO_MODER_MODE8_Msk,
        GPIO_PA8_GPO_MODE
    );

    /* LED is active-low so initialize the pin to logic level high */
    SET_BIT(GPIOA->BSRR, GPIO_PA8_BS);
}

/*!
    @brief Turn on the LED
*/
void led_on(void) {
    SET_BIT(GPIOA->BSRR, GPIO_PA8_BR);
    led_status = 1;
}

/*!
    @brief Turn off the LED
*/
void led_off(void) {
    SET_BIT(GPIOA->BSRR, GPIO_PA8_BS);
    led_status = 0;
}

/*!
    @brief Toggle the LED
*/
void led_toggle(void) {
    if (led_status) {
        led_off();
    }
    else {
        led_on();
    }
}