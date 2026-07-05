/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ssd1306.h"
#include "fonts.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RTC_INIT_FLAG  0x12345678
#define TIME_CMD_LEN   15
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

RTC_HandleTypeDef hrtc;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
RTC_TimeTypeDef sTime;
RTC_DateTypeDef sDate;
char timeStr[20];
char dateStr[20];
uint8_t uartRxByte;
uint8_t timeRxBuf[TIME_CMD_LEN];
uint8_t timeProcessBuf[TIME_CMD_LEN];
uint8_t timeRxIndex;
volatile uint8_t timeCommandReady;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_RTC_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
HAL_StatusTypeDef RTC_SetFromPC(const uint8_t *buf, uint16_t len);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static uint8_t IsLeapYear(uint16_t year)
{
    return ((year % 4U) == 0U && (((year % 100U) != 0U) || ((year % 400U) == 0U)));
}

static uint8_t DaysInMonth(uint16_t year, uint8_t month)
{
    static const uint8_t daysTable[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (month < 1U || month > 12U)
    {
        return 0U;
    }

    if (month == 2U && IsLeapYear(year))
    {
        return 29U;
    }

    return daysTable[month - 1U];
}

static uint8_t CalculateWeekDay(uint16_t year, uint8_t month, uint8_t day)
{
    static const uint8_t monthOffset[12] = {
        0, 3, 2, 5, 0, 3,
        5, 1, 4, 6, 2, 4
    };
    uint16_t calcYear = year;
    uint8_t weekDay;

    if (month < 3U)
    {
        calcYear--;
    }

    weekDay = (uint8_t)((calcYear + calcYear / 4U - calcYear / 100U +
                         calcYear / 400U + monthOffset[month - 1U] + day) % 7U);

    if (weekDay == 0U)
    {
        return RTC_WEEKDAY_SUNDAY;
    }

    return weekDay;
}

static uint8_t Parse2Digits(const uint8_t *p)
{
    return (uint8_t)((p[0] - '0') * 10U + (p[1] - '0'));
}

static uint16_t Parse4Digits(const uint8_t *p)
{
    return (uint16_t)((p[0] - '0') * 1000U +
                      (p[1] - '0') * 100U +
                      (p[2] - '0') * 10U +
                      (p[3] - '0'));
}

int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_I2C1_Init();
	MX_USART1_UART_Init();
	MX_RTC_Init();
/* USER CODE BEGIN 2 */
	SSD1306_Init();

SSD1306_Fill(Black);

SSD1306_SetCursor(20, 20);

SSD1306_WriteString("HELLO",
                    Font_11x18,
                    White);

	SSD1306_UpdateScreen();

HAL_UART_Receive_IT(&huart1, &uartRxByte, 1);
/* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */
    if (timeCommandReady)
    {
      uint8_t i;
      HAL_StatusTypeDef syncStatus;

      __disable_irq();
      for (i = 0U; i < TIME_CMD_LEN; i++)
      {
        timeProcessBuf[i] = timeRxBuf[i];
      }
      timeCommandReady = 0U;
      __enable_irq();

      syncStatus = RTC_SetFromPC(timeProcessBuf, TIME_CMD_LEN);
      if (syncStatus == HAL_OK)
      {
        const uint8_t okMsg[] = "RTC SYNC OK\r\n";
        HAL_UART_Transmit(&huart1, (uint8_t *)okMsg, sizeof(okMsg) - 1U, 100U);
      }
      else
      {
        const uint8_t errMsg[] = "RTC SYNC ERROR\r\n";
        HAL_UART_Transmit(&huart1, (uint8_t *)errMsg, sizeof(errMsg) - 1U, 100U);
      }
    }

    HAL_RTC_GetTime(&hrtc,
                    &sTime,
                    RTC_FORMAT_BIN);

    HAL_RTC_GetDate(&hrtc,
                    &sDate,
                    RTC_FORMAT_BIN);

    sprintf(timeStr,
            "%02d:%02d:%02d",
            sTime.Hours,
            sTime.Minutes,
            sTime.Seconds);

    sprintf(dateStr,
            "20%02d-%02d-%02d",
            sDate.Year,
            sDate.Month,
            sDate.Date);

    SSD1306_Fill(Black);

    SSD1306_SetCursor(15, 10);

    SSD1306_WriteString(timeStr,
                        Font_11x18,
                        White);

    SSD1306_SetCursor(20, 40);

    SSD1306_WriteString(dateStr,
                        Font_7x10,
                        White);

    SSD1306_UpdateScreen();

    HAL_Delay(200);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{
  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};

  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;

  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* ??RTC??????? */
  if (HAL_RTCEx_BKUPRead(&hrtc, RTC_BKP_DR0) != RTC_INIT_FLAG)
  {
    /* ?????,?????? */

    sTime.Hours = 0x20;
    sTime.Minutes = 0x30;
    sTime.Seconds = 0x00;
    sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime.StoreOperation = RTC_STOREOPERATION_RESET;

    if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
    {
      Error_Handler();
    }

    sDate.WeekDay = RTC_WEEKDAY_SATURDAY;
    sDate.Month = RTC_MONTH_JULY;
    sDate.Date = 0x04;
    sDate.Year = 0x26;

    if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK)
    {
      Error_Handler();
    }

    /* ??RTC???????? */
    HAL_RTCEx_BKUPWrite(&hrtc,
                        RTC_BKP_DR0,
                        RTC_INIT_FLAG);
  }
}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
HAL_StatusTypeDef RTC_SetFromPC(const uint8_t *buf, uint16_t len)
{
  uint8_t i;
  uint16_t year;
  uint8_t month;
  uint8_t day;
  uint8_t hour;
  uint8_t minute;
  uint8_t second;
  RTC_TimeTypeDef newTime = {0};
  RTC_DateTypeDef newDate = {0};

  if (buf == NULL || len != TIME_CMD_LEN || buf[0] != 'T')
  {
    return HAL_ERROR;
  }

  for (i = 1U; i < TIME_CMD_LEN; i++)
  {
    if (buf[i] < '0' || buf[i] > '9')
    {
      return HAL_ERROR;
    }
  }

  year = Parse4Digits(&buf[1]);
  month = Parse2Digits(&buf[5]);
  day = Parse2Digits(&buf[7]);
  hour = Parse2Digits(&buf[9]);
  minute = Parse2Digits(&buf[11]);
  second = Parse2Digits(&buf[13]);

  if (year < 2000U || year > 2099U)
  {
    return HAL_ERROR;
  }

  if (month < 1U || month > 12U || day < 1U || day > DaysInMonth(year, month))
  {
    return HAL_ERROR;
  }

  if (hour > 23U || minute > 59U || second > 59U)
  {
    return HAL_ERROR;
  }

  newTime.Hours = hour;
  newTime.Minutes = minute;
  newTime.Seconds = second;
  newTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  newTime.StoreOperation = RTC_STOREOPERATION_RESET;

  newDate.Year = (uint8_t)(year - 2000U);
  newDate.Month = month;
  newDate.Date = day;
  newDate.WeekDay = CalculateWeekDay(year, month, day);

  if (HAL_RTC_SetTime(&hrtc, &newTime, RTC_FORMAT_BIN) != HAL_OK)
  {
    return HAL_ERROR;
  }

  if (HAL_RTC_SetDate(&hrtc, &newDate, RTC_FORMAT_BIN) != HAL_OK)
  {
    return HAL_ERROR;
  }

  HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR0, RTC_INIT_FLAG);

  return HAL_OK;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {
    if (timeCommandReady == 0U && uartRxByte == 'T')
    {
      timeRxIndex = 0U;
      timeRxBuf[timeRxIndex++] = uartRxByte;
    }
    else if (timeCommandReady == 0U && timeRxIndex > 0U)
    {
      timeRxBuf[timeRxIndex++] = uartRxByte;
      if (timeRxIndex >= TIME_CMD_LEN)
      {
        timeRxIndex = 0U;
        timeCommandReady = 1U;
      }
    }

    HAL_UART_Receive_IT(&huart1, &uartRxByte, 1);
  }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
