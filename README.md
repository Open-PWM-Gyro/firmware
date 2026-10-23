![Static Badge](https://img.shields.io/badge/STATUS-WIP-b388eb?style=for-the-badge&logoSize=auto)

# Overview

Firmware for the Open PWM Gyro

The Open PWM Gyro board design can be found [here](https://github.com/jerinabr/Open-PWM-Gyro-Hardware#)

This gyro will have a few modes including but not limited to:

- Off
  - Directly pass the RX output to the channels without any stabilization input
- Stabilize
  - Counteract any unwanted rotational forces that act on the plane due to wind or aircraft instability
- Hold
  - Try to maintain the aircraft's current orientation. This is a step above stabilize.
- Level
  - Bring the aircraft to level flight when the controls are centered. This is useful if you panic or lose orientation during a maneuver.
- Angle Limit
  - Limit the roll and pitch angles of the aircraft and return to level flight when the pitch and roll inputs are centered

Each mode will be configrable via USB with an app that I need to make lol

The data input to the gyro is via IBUS or CRSF through the top (SER) header

# Hardware Revisions

| Revision | MCU                                  | Clock source                          |
| -------- | ------------------------------------ | ------------------------------------- |
| Rev 1    | STM32G431KBT6 (LQFP32, Cortex-M4)    | 16 MHz crystal + PLL (160 MHz)        |
| Rev 2    | STM32C551KCU6 (UFQFPN32, Cortex-M33) | Internal 144 MHz HSI (±1 %), no crystal |

The `main` branch targets Rev 1. The `rev2` branch targets Rev 2.

## Rev 2 Peripheral Map

| Function           | Pin  | Peripheral                  | AF  |
| ------------------ | ---- | --------------------------- | --- |
| CH1 PWM            | PB5  | TIM5_CH2 (32-bit)           | 2   |
| CH2 PWM            | PB4  | TIM5_CH1 (32-bit)           | 2   |
| CH3-CH6 PWM        | PA0-PA3 | TIM2_CH1-CH4 (32-bit)    | 1   |
| Receiver serial    | PB6  | USART1 (TX/RX swapped, or half-duplex) | 7 |
| IMU CS             | PA4  | GPIO (software chip select) | -   |
| IMU SCK/MISO/MOSI  | PA5/PA6/PA7 | SPI1 + LPDMA1 CH0 (RX) / CH1 (TX) | 5 |
| IMU INT1           | PB0  | EXTI0 (falling edge)        | -   |
| Red / blue LED     | PA8 / PA9 | GPIO, active-low (TIM1_CH1/CH2 capable) | - |
| V_ESC sense        | PB1  | ADC2_IN7 (47k/10k divider)  | -   |
| USB D- / D+        | PA11 / PA12 | USB FS device        | -   |
| SWDIO / SWCLK / SWO | PA13 / PA14 / PB3 | Debug, debug text over ITM | 0 |
| BOOT0              | PH2  | Boot switch                 | -   |

Clocking: SYSCLK = HSIS (144 MHz), all buses at 144 MHz, timers tick at 1 MHz. The USB kernel clock is HSIDIV3 (48 MHz) and the CRS trims the HSI against USB start-of-frame packets while the board is plugged in.

Debug output (`print_gyro()` etc.) goes out over SWO (ITM stimulus port 0) since the ST USB device library used on Rev 1 has no STM32C5 port.

# Design

The hardware interfaces in this firmware are written with as little HAL and LL usage as possible

This is for two main reasons:

1. This is my first project with a "bare" microcontroller instead of the typical dev board and I've never used an STM32 before so I want to get familiar with the underlying hardware
2. Unlike a company, I have no deadlines so I don't need to speed up my workflow by using HAL

# Task List

## Hardware Interfaces

- [x] Create IMU library
  - [x] Create SPI driver
  - [x] Create ICM-42605 wrapper
- [X] Create PWM library for channels
  - [X] Create timer driver
  - [X] Create PWM wrapper
- [X] Create receiver serial library
  - [X] Create UART driver
  - [X] Create serial decoder for different RX protocols
    - [X] Create IBUS decoder
    - [ ] Create CRSF decoder
- [ ] Create USB library for device configuration
  - [ ] Bring up USB CDC on Rev 2 (USB DRD FS peripheral, CRS already running)
  - [ ] Implement DFU
  - [ ] Create configuration registers
- [ ] Create flash library to store configuration
  - [ ] Create flash driver

## Data Processing

- [x] Add sensor fusion library/algorithm
- [ ] Implement gyro modes
  - [ ] Off
  - [ ] Stabilize
  - [ ] Hold
  - [ ] Level
  - [ ] Angle limit
- [ ] Think of more stuff to implement
