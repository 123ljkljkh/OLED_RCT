# OLED_RTC

STM32F407 Keil MDK project for an SSD1306 OLED display over I2C.

## Contents

- `OLED/`: SSD1306 display driver and font definitions.
- `RTE/`: Keil runtime environment component configuration.
- `DebugConfig/`: debugger configuration for the target device.
- `startup_stm32f407xx.s`: STM32F407 startup assembly.
- `OLED_RTC.uvprojx`: Keil uVision project file.
- `OLED_RTC.uvoptx`: Keil uVision project options.

## Notes

Generated build outputs are ignored by Git. Rebuild the project in Keil uVision
to regenerate object files, listings, maps, and firmware images.
