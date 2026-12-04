/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include "functions_ge3.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
// Salidas del Ejercicio 3: 2048 muestras de 16 bits (4 KB c/u).
// Se declaran globales porque no entran en el stack (1 KB por defecto)
int16_t eco_C[LONGITUD_EJ3], eco_ASM[LONGITUD_EJ3], eco_DSP[LONGITUD_EJ3];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  // Habilitación del contador de ciclos (DWT->CYCCNT)
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;   // Habilita el bloque de traza (DWT)
  DWT->CTRL |= 1 << DWT_CTRL_CYCCNTENA_Pos;         // Habilita el contador de ciclos

  /* ----------- Ejercicio 1 ----------- */
  uint32_t pot_C, pot_ASM, pot_DSP;
  volatile uint32_t ciclos_C_ej1, ciclos_ASM_ej1, ciclos_DSP_ej1;

  DWT->CYCCNT = 0;
  pot_C = potencia((int16_t *)vectorIn_ej1, LONGITUD_EJ1);
  ciclos_C_ej1 = DWT->CYCCNT;

  DWT->CYCCNT = 0;
  pot_ASM = asm_potencia((int16_t *)vectorIn_ej1, LONGITUD_EJ1);
  ciclos_ASM_ej1 = DWT->CYCCNT;

  DWT->CYCCNT = 0;
  pot_DSP = asm_potencia_DSP((int16_t *)vectorIn_ej1, LONGITUD_EJ1);
  ciclos_DSP_ej1 = DWT->CYCCNT;
  // Esperado: 1100 (suma de cuadrados = 11000, N = 10)
  /* ----------- Ejercicio 1 ----------- */

  /* ----------- Ejercicio 2 ----------- */
  int8_t e_C[LONGITUD_EJ2], e_ASM[LONGITUD_EJ2], e_DSP[LONGITUD_EJ2];
  volatile uint32_t ciclos_C_ej2, ciclos_ASM_ej2, ciclos_DSP_ej2;

  DWT->CYCCNT = 0;
  medDif(e_C, (int8_t *)vecX_ej2, (int8_t *)vecY_ej2, LONGITUD_EJ2);
  ciclos_C_ej2 = DWT->CYCCNT;

  DWT->CYCCNT = 0;
  asm_medDif(e_ASM, (int8_t *)vecX_ej2, (int8_t *)vecY_ej2, LONGITUD_EJ2);
  ciclos_ASM_ej2 = DWT->CYCCNT;

  DWT->CYCCNT = 0;
  asm_medDif_DSP(e_DSP, (int8_t *)vecX_ej2, (int8_t *)vecY_ej2, LONGITUD_EJ2);
  ciclos_DSP_ej2 = DWT->CYCCNT;
  // Esperado: 40, 50, -30, -128, 80, -90, 30, 127, 2, 5, 7, 10, -3, -5, -8, -10
  /* ----------- Ejercicio 2 ----------- */

  /* ----------- Ejercicio 3 ----------- */
  volatile uint32_t ciclos_C_ej3, ciclos_ASM_ej3, ciclos_DSP_ej3;
  uint8_t ecoIgual_ASM, ecoIgual_DSP;

  DWT->CYCCNT = 0;
  eco((int16_t *)signal_ej3, eco_C, LONGITUD_EJ3);
  ciclos_C_ej3 = DWT->CYCCNT;

  DWT->CYCCNT = 0;
  asm_eco((int16_t *)signal_ej3, eco_ASM, LONGITUD_EJ3);
  ciclos_ASM_ej3 = DWT->CYCCNT;

  DWT->CYCCNT = 0;
  asm_eco_DSP((int16_t *)signal_ej3, eco_DSP, LONGITUD_EJ3);
  ciclos_DSP_ej3 = DWT->CYCCNT;

  // Como son 2048 muestras, se comparan los vectores completos contra la versión en C
  ecoIgual_ASM = (memcmp(eco_C, eco_ASM, sizeof(eco_C)) == 0);   // Esperado: 1
  ecoIgual_DSP = (memcmp(eco_C, eco_DSP, sizeof(eco_C)) == 0);   // Esperado: 1
  // Muestras para controlar a mano (eco_C, eco_ASM y eco_DSP):
  //   [32]   = 6400  (pico del 1er estímulo, antes del eco: copia)
  //   [914]  = 3200  (eco del pico: 0 + 6400/2)
  //   [1149] = -476  (eco de signal[267] = -951 -> -951>>1 = -476)
  //   [1530] = 2250  (eco de signal[648] = 4500)
  /* ----------- Ejercicio 3 ----------- */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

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

#ifdef  USE_FULL_ASSERT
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
