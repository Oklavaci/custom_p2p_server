# custom_p2p_server

STM32WB55 firmware that captures images from an OV7670 camera and sends them over Bluetooth Low Energy as notifications. It also has a writable characteristic that toggles an LED.

This is an earlier version of [STM32WB55-IoT-Project](https://github.com/Oklavaci/STM32WB55-IoT-Project), which has more documentation.

## Hardware

- NUCLEO-WB55RG board (STM32WB55RG)
- OV7670 camera module, configured over I2C

## Main files

| Path | Purpose |
|---|---|
| `Core/Src/main.c` | Peripheral setup, camera start and main loop |
| `STM32_WPAN/App/OV7670_wb55_lib.c` | Camera driver and frame capture |
| `STM32_WPAN/App/custom_app.c` | BLE application: LED control and image notifications |
| `STM32_WPAN/App/custom_stm.c` | BLE service and characteristics |
| `ble_custom_p2p_v2.ioc` | STM32CubeMX pin and peripheral configuration |

## Build

Import the folder into STM32CubeIDE as an existing project, then build and flash it. The project was generated with STM32Cube FW_WB V1.14.1. The board's wireless coprocessor also needs a compatible ST BLE stack.
