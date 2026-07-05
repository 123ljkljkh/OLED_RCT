# OLED_RTC

STM32F407 RTC clock project that displays the current time and date on an SSD1306 OLED module over I2C.

## Overview

This project is generated with STM32CubeMX and targets the Keil MDK-ARM toolchain. The firmware initializes the STM32F407 HAL, RTC, I2C1, USART1, and GPIO peripherals, then refreshes an SSD1306 OLED screen with RTC time and calendar data.

The repository also includes a small Python helper, `sync_rtc_time.py`, for sending the host computer time to the board over a serial port.

## Hardware

- MCU: STM32F407V(E-G)Tx
- OLED: SSD1306-compatible display on I2C1
- I2C pins: PB6 (SCL), PB7 (SDA)
- UART: USART1 on PA9 (TX), PA10 (RX)
- RTC clock source: LSI

## Project Structure

- `Core/`: STM32 application code, interrupt handlers, and HAL MSP setup.
- `Drivers/`: STM32 HAL, CMSIS, and device support files.
- `MDK-ARM/`: Keil uVision project, startup file, RTE configuration, and OLED driver sources.
- `OLED_RTC.ioc`: STM32CubeMX project configuration.
- `sync_rtc_time.py`: Python serial helper for RTC time synchronization.

## Main Features

- Initializes RTC in 24-hour mode.
- Calculates weekday information for calendar dates.
- Reads RTC time/date in the main loop.
- Displays formatted time and date on SSD1306 OLED.
- Redirects `printf` output to USART1.
- Keeps generated build outputs out of version control.

## Build and Flash

1. Open `MDK-ARM/OLED_RTC.uvprojx` in Keil uVision.
2. Select the configured STM32F407 target.
3. Build the project.
4. Flash the firmware to the board with your configured debugger.

If peripheral settings need to change, open `OLED_RTC.ioc` in STM32CubeMX, regenerate the project, and rebuild in Keil.

## Serial Time Sync

Install `pyserial`, connect the board to the configured serial port, then run:

```bash
python sync_rtc_time.py
```

The script currently uses `COM5` at `115200` baud and sends a timestamp in the format:

```text
TYYYYMMDDHHMMSS
```

Update `PORT` in `sync_rtc_time.py` if your board appears on a different serial port.
