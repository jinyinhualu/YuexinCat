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
#include "spi.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "oled.h"
#include "font.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define CAT1_COUNT  27
#define CAT2_COUNT  11
#define CAT3_COUNT  11
#define CAT1_REPEAT      2
#define CAT2_REPEAT      1
#define CAT3_REPEAT      1
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_SPI3_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(100); // 等待OLED上电稳定
  OLED_Init();

  uint16_t frame = 0;

  const Image* const cat1Imgs[] = {
    &cat1Img, &cat2Img, &cat3Img, &cat4Img, &cat5Img, &cat6Img, &cat7Img,
    &cat8Img, &cat9Img, &cat10Img, &cat11Img, &cat12Img, &cat13Img, &cat14Img, &cat15Img,
    &cat16Img, &cat17Img, &cat18Img, &cat19Img, &cat20Img, &cat21Img, &cat22Img, &cat23Img,
    &cat24Img, &cat25Img, &cat26Img, &cat27Img
  };

  const Image* const cat2Imgs[] = {
    &cat2_1Img, &cat2_2Img, &cat2_3Img, &cat2_4Img, &cat2_5Img, &cat2_6Img, &cat2_7Img,
    &cat2_8Img, &cat2_9Img, &cat2_10Img, &cat2_11Img
  };

  const Image* const cat3Imgs[] = {
    &cat3_1Img, &cat3_2Img, &cat3_3Img, &cat3_4Img, &cat3_5Img, &cat3_6Img, &cat3_7Img,
    &cat3_8Img, &cat3_9Img, &cat3_10Img, &cat3_11Img
  };

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    OLED_NewFrame();

    if (frame < 36 * 2) {
      if (frame < 36) {
        OLED_DrawImage(31, 0, cat1Imgs[frame++ % CAT1_COUNT], OLED_COLOR_NORMAL);
      }
      else {
        OLED_DrawImage(0, 0, cat1Imgs[frame % CAT1_COUNT], OLED_COLOR_NORMAL);
        OLED_DrawImage(64, 0, cat1Imgs[frame++ % CAT1_COUNT], OLED_COLOR_NORMAL);
      }
    }
    else if (frame < 36 * 3) {
      OLED_DrawImage(31, 0, cat2Imgs[(frame++ - CAT1_COUNT * CAT1_REPEAT) % CAT2_COUNT], OLED_COLOR_NORMAL);
    }
    else if (frame < 36 * 4) {
      OLED_DrawImage(31, 0, cat3Imgs[(frame++ - CAT1_COUNT * CAT1_REPEAT - CAT2_COUNT * CAT2_REPEAT) % CAT3_COUNT], OLED_COLOR_NORMAL);
    }
    else {
      OLED_DrawImage(31, 0, cat1Imgs[frame = 0], OLED_COLOR_NORMAL);
    }

    OLED_ShowFrame();

    HAL_Delay(50);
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 72;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
