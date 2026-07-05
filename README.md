# OLED_RTC

基于 STM32F407 的 RTC 时钟显示项目，通过 I2C 驱动 SSD1306 OLED 屏幕，实时显示当前时间和日期。

## 项目简介

本项目由 STM32CubeMX 生成，使用 Keil MDK-ARM 工具链开发。固件会初始化 STM32F407 的 HAL 库、RTC、I2C1、USART1 和 GPIO 外设，然后循环读取 RTC 时间与日期，并刷新显示到 SSD1306 OLED 屏幕上。

仓库中还包含一个 Python 辅助脚本 `sync_rtc_time.py`，可通过串口把电脑当前时间发送到开发板，用于 RTC 校时。

## 硬件配置

- MCU: STM32F407V(E-G)Tx
- OLED: SSD1306 兼容屏幕，连接到 I2C1
- I2C 引脚: PB6 (SCL), PB7 (SDA)
- 串口: USART1，PA9 (TX), PA10 (RX)
- RTC 时钟源: LSI

## 项目结构

- `Core/`: STM32 应用代码、中断处理和 HAL MSP 初始化代码。
- `Drivers/`: STM32 HAL、CMSIS 和芯片支持文件。
- `MDK-ARM/`: Keil uVision 工程、启动文件、RTE 配置和 OLED 驱动源码。
- `OLED_RTC.ioc`: STM32CubeMX 工程配置文件。
- `sync_rtc_time.py`: 用于 RTC 串口校时的 Python 辅助脚本。

## 主要功能

- 使用 24 小时制初始化 RTC。
- 根据日期计算星期信息。
- 在主循环中读取 RTC 时间和日期。
- 将格式化后的时间和日期显示到 SSD1306 OLED 屏幕。
- 将 `printf` 输出重定向到 USART1。
- 通过 `.gitignore` 排除 Keil 构建产物和临时文件。

## 编译与烧录

1. 使用 Keil uVision 打开 `MDK-ARM/OLED_RTC.uvprojx`。
2. 选择已配置好的 STM32F407 目标。
3. 编译工程。
4. 使用已配置的调试器将固件烧录到开发板。

如果需要修改外设配置，可在 STM32CubeMX 中打开 `OLED_RTC.ioc`，重新生成工程后再回到 Keil 编译。

## 串口校时

安装 `pyserial`，将开发板连接到配置好的串口，然后运行：

```bash
python sync_rtc_time.py
```

脚本当前使用 `COM5` 和 `115200` 波特率，并发送如下格式的时间戳：

```text
TYYYYMMDDHHMMSS
```

如果开发板对应的串口号不同，请修改 `sync_rtc_time.py` 中的 `PORT` 配置。
