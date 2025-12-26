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


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

// Define your data structure (Must be multiple of 16 bytes for U5)
//Alignment: Since the STM32U5 requires Quad-word (128-bit) writes,
//always ensure your Config_t size is a multiple of 16 bytes (using padding variables if needed)
// to keep the programming logic simple and clean.
typedef struct {
    /* Data Fields (Total 44 bytes / 11 words) */
    uint32_t config_id;
    float calibration_value;
    uint32_t update_count;
    char device_name[16];
    uint32_t padding[4];      // Padding to reach 11 words

    /* Integrity Field (4 bytes / 1 word) */
    uint32_t crc;             // Must be the last word
    						//total remains 48 bytes (16*3)
} Config_t;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

CRC_HandleTypeDef hcrc;

UART_HandleTypeDef hlpuart1;

TIM_HandleTypeDef htim6;

SRAM_HandleTypeDef hsram1;
SRAM_HandleTypeDef hsram2;
SRAM_HandleTypeDef hsram3;
SRAM_HandleTypeDef hsram4;

/* USER CODE BEGIN PV */

// Pointer to read directly from the reserved Flash address
#define CONFIG_ADDR 0x081FE000
const Config_t *FlashConfig = (Config_t *)CONFIG_ADDR;

#define CMD_BUFFER_SIZE 64
uint8_t cmd_buffer[CMD_BUFFER_SIZE];
uint8_t cmd_index = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_CRC_Init(void);
static void MX_TIM6_Init(void);
static void MX_FMC_Init(void);
/* USER CODE BEGIN PFP */
// 2. Function Prototypes
void Display_Config(void);
HAL_StatusTypeDef Update_And_Save_Config(float new_calib, uint32_t new_id);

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
  MX_LPUART1_UART_Init();
  MX_CRC_Init();
  MX_TIM6_Init();
  MX_FMC_Init();
  /* USER CODE BEGIN 2 */

  // START THE TIMER HERE
  HAL_TIM_Base_Start(&htim6);

  printf("\r\n--- System Boot ---\r\n");
  // Check if the stored configuration is valid
  uint32_t boot_crc = HAL_CRC_Calculate(&hcrc, (uint32_t*)FlashConfig, 11);
  if (FlashConfig->crc == boot_crc)
  {
      printf("[OK] Configuration Verified. ID: %lu\r\n", FlashConfig->config_id);
  }
  else
  {
      printf("[WARN] Invalid CRC! Initializing Factory Defaults...\r\n");
      // Automatically write safe values so the system can start
      if (Update_And_Save_Config(1.0f, 1000) == HAL_OK)
      {
          printf("[OK] Defaults Written Successfully.\r\n");
      }
      else
      {
          printf("[ERROR] Flash Hardware Failure!\r\n");
          // You might want to call Error_Handler() here in a real critical system
      }
  }

  //initialize wiznet modules
  NM_Init();


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	// Reset Hardware Timer counts to 0 at the absolute start of the loop
	__HAL_TIM_SET_COUNTER(&htim6, 0);

	// Now using printf instead of sprintf + Transmit
	//printf("RTSD, EIG\r\n"); // plz note for making this printf work __io_putchar() was modified, /n is reqd to make it work

	// Routine Job: Toggle LED
	HAL_GPIO_TogglePin(DBG_LED_GPIO_Port, DBG_LED_Pin);

	// Wait Loop: Poll until timer reaches 10,000 (1 second)
	// The CPU stays in this loop for the remainder of the 1000ms
	while (__HAL_TIM_GET_COUNTER(&htim6) < 10000)
	{
		// Receive config params from UART
		/* Check for UART input (1 byte at a time) */
		uint8_t rx_byte;
		if (HAL_UART_Receive(&hlpuart1, &rx_byte, 1, 0) == HAL_OK)
		{
			// Echo the character back to Tera Term so you can see what you type
			HAL_UART_Transmit(&hlpuart1, &rx_byte, 1, 10);

			// Check for Enter key (Carriage Return '\r' or New Line '\n')
			if (rx_byte == '\r' || rx_byte == '\n')
			{
				cmd_buffer[cmd_index] = '\0'; // Null-terminate the string
				printf("\r\nProcessing: %s\r\n", cmd_buffer);

				// Command Parsing
				if (strcmp((char*)cmd_buffer, "d") == 0)
				{
					Display_Config();
				}
				else if (strncmp((char*)cmd_buffer, "CAL ", 4) == 0)
				{
					float val = strtof((char*)&cmd_buffer[4], NULL);
					if (Update_And_Save_Config(val, FlashConfig->config_id) == HAL_OK) {
						printf("Calibration Updated to %.2f\r\n", val);
					}
				}

				// Reset buffer for next command
				cmd_index = 0;
				memset(cmd_buffer, 0, CMD_BUFFER_SIZE);
				printf("> "); // Command prompt
			}
			else if (cmd_index < CMD_BUFFER_SIZE - 1)
			{
				// Store character and increment index
				cmd_buffer[cmd_index++] = rx_byte;
			}
		}

	}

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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMBOOST = RCC_PLLMBOOST_DIV4;
  RCC_OscInitStruct.PLL.PLLM = 3;
  RCC_OscInitStruct.PLL.PLLN = 15;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLLVCIRANGE_1;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enables the Clock Security System
  */
  HAL_RCC_EnableCSS();
}

/**
  * @brief CRC Initialization Function
  * @param None
  * @retval None
  */
static void MX_CRC_Init(void)
{

  /* USER CODE BEGIN CRC_Init 0 */

  /* USER CODE END CRC_Init 0 */

  /* USER CODE BEGIN CRC_Init 1 */

  /* USER CODE END CRC_Init 1 */
  hcrc.Instance = CRC;
  hcrc.Init.DefaultPolynomialUse = DEFAULT_POLYNOMIAL_ENABLE;
  hcrc.Init.DefaultInitValueUse = DEFAULT_INIT_VALUE_ENABLE;
  hcrc.Init.InputDataInversionMode = CRC_INPUTDATA_INVERSION_NONE;
  hcrc.Init.OutputDataInversionMode = CRC_OUTPUTDATA_INVERSION_DISABLE;
  hcrc.InputDataFormat = CRC_INPUTDATA_FORMAT_BYTES;
  if (HAL_CRC_Init(&hcrc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CRC_Init 2 */

  /* USER CODE END CRC_Init 2 */

}

/**
  * @brief LPUART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_LPUART1_UART_Init(void)
{

  /* USER CODE BEGIN LPUART1_Init 0 */

  /* USER CODE END LPUART1_Init 0 */

  /* USER CODE BEGIN LPUART1_Init 1 */

  /* USER CODE END LPUART1_Init 1 */
  hlpuart1.Instance = LPUART1;
  hlpuart1.Init.BaudRate = 115200;
  hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
  hlpuart1.Init.StopBits = UART_STOPBITS_1;
  hlpuart1.Init.Parity = UART_PARITY_NONE;
  hlpuart1.Init.Mode = UART_MODE_TX_RX;
  hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  hlpuart1.FifoMode = UART_FIFOMODE_DISABLE;
  if (HAL_UART_Init(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&hlpuart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&hlpuart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LPUART1_Init 2 */

  /* USER CODE END LPUART1_Init 2 */

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 12000-1;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 65535;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/* FMC initialization function */
static void MX_FMC_Init(void)
{

  /* USER CODE BEGIN FMC_Init 0 */

  /* USER CODE END FMC_Init 0 */

  FMC_NORSRAM_TimingTypeDef Timing = {0};

  /* USER CODE BEGIN FMC_Init 1 */

  /* USER CODE END FMC_Init 1 */

  /** Perform the SRAM1 memory initialization sequence
  */
  hsram1.Instance = FMC_NORSRAM_DEVICE;
  hsram1.Extended = FMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram1.Init */
  hsram1.Init.NSBank = FMC_NORSRAM_BANK1;
  hsram1.Init.DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE;
  hsram1.Init.MemoryType = FMC_MEMORY_TYPE_SRAM;
  hsram1.Init.MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram1.Init.BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE;
  hsram1.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram1.Init.WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS;
  hsram1.Init.WriteOperation = FMC_WRITE_OPERATION_ENABLE;
  hsram1.Init.WaitSignal = FMC_WAIT_SIGNAL_DISABLE;
  hsram1.Init.ExtendedMode = FMC_EXTENDED_MODE_DISABLE;
  hsram1.Init.AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram1.Init.WriteBurst = FMC_WRITE_BURST_DISABLE;
  hsram1.Init.ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
  hsram1.Init.WriteFifo = FMC_WRITE_FIFO_ENABLE;
  hsram1.Init.NBLSetupTime = 0;
  hsram1.Init.PageSize = FMC_PAGE_SIZE_NONE;
  hsram1.Init.MaxChipSelectPulse = DISABLE;
  /* Timing */
  Timing.AddressSetupTime = 4;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 10;
  Timing.DataHoldTime = 0;
  Timing.BusTurnAroundDuration = 2;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FMC_ACCESS_MODE_A;
  /* ExtTiming */

  if (HAL_SRAM_Init(&hsram1, &Timing, NULL) != HAL_OK)
  {
    Error_Handler( );
  }

  /** Perform the SRAM2 memory initialization sequence
  */
  hsram2.Instance = FMC_NORSRAM_DEVICE;
  hsram2.Extended = FMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram2.Init */
  hsram2.Init.NSBank = FMC_NORSRAM_BANK2;
  hsram2.Init.DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE;
  hsram2.Init.MemoryType = FMC_MEMORY_TYPE_SRAM;
  hsram2.Init.MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram2.Init.BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE;
  hsram2.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram2.Init.WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS;
  hsram2.Init.WriteOperation = FMC_WRITE_OPERATION_ENABLE;
  hsram2.Init.WaitSignal = FMC_WAIT_SIGNAL_DISABLE;
  hsram2.Init.ExtendedMode = FMC_EXTENDED_MODE_DISABLE;
  hsram2.Init.AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram2.Init.WriteBurst = FMC_WRITE_BURST_DISABLE;
  hsram2.Init.ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
  hsram2.Init.WriteFifo = FMC_WRITE_FIFO_ENABLE;
  hsram2.Init.NBLSetupTime = 0;
  hsram2.Init.PageSize = FMC_PAGE_SIZE_NONE;
  hsram2.Init.MaxChipSelectPulse = DISABLE;
  /* Timing */
  Timing.AddressSetupTime = 4;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 10;
  Timing.DataHoldTime = 0;
  Timing.BusTurnAroundDuration = 2;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FMC_ACCESS_MODE_A;
  /* ExtTiming */

  if (HAL_SRAM_Init(&hsram2, &Timing, NULL) != HAL_OK)
  {
    Error_Handler( );
  }

  /** Perform the SRAM3 memory initialization sequence
  */
  hsram3.Instance = FMC_NORSRAM_DEVICE;
  hsram3.Extended = FMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram3.Init */
  hsram3.Init.NSBank = FMC_NORSRAM_BANK3;
  hsram3.Init.DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE;
  hsram3.Init.MemoryType = FMC_MEMORY_TYPE_SRAM;
  hsram3.Init.MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram3.Init.BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE;
  hsram3.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram3.Init.WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS;
  hsram3.Init.WriteOperation = FMC_WRITE_OPERATION_ENABLE;
  hsram3.Init.WaitSignal = FMC_WAIT_SIGNAL_DISABLE;
  hsram3.Init.ExtendedMode = FMC_EXTENDED_MODE_DISABLE;
  hsram3.Init.AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram3.Init.WriteBurst = FMC_WRITE_BURST_DISABLE;
  hsram3.Init.ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
  hsram3.Init.WriteFifo = FMC_WRITE_FIFO_ENABLE;
  hsram3.Init.NBLSetupTime = 0;
  hsram3.Init.PageSize = FMC_PAGE_SIZE_NONE;
  hsram3.Init.MaxChipSelectPulse = DISABLE;
  /* Timing */
  Timing.AddressSetupTime = 4;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 10;
  Timing.DataHoldTime = 0;
  Timing.BusTurnAroundDuration = 2;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FMC_ACCESS_MODE_A;
  /* ExtTiming */

  if (HAL_SRAM_Init(&hsram3, &Timing, NULL) != HAL_OK)
  {
    Error_Handler( );
  }

  /** Perform the SRAM4 memory initialization sequence
  */
  hsram4.Instance = FMC_NORSRAM_DEVICE;
  hsram4.Extended = FMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram4.Init */
  hsram4.Init.NSBank = FMC_NORSRAM_BANK4;
  hsram4.Init.DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE;
  hsram4.Init.MemoryType = FMC_MEMORY_TYPE_SRAM;
  hsram4.Init.MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram4.Init.BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE;
  hsram4.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram4.Init.WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS;
  hsram4.Init.WriteOperation = FMC_WRITE_OPERATION_ENABLE;
  hsram4.Init.WaitSignal = FMC_WAIT_SIGNAL_DISABLE;
  hsram4.Init.ExtendedMode = FMC_EXTENDED_MODE_DISABLE;
  hsram4.Init.AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram4.Init.WriteBurst = FMC_WRITE_BURST_DISABLE;
  hsram4.Init.ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
  hsram4.Init.WriteFifo = FMC_WRITE_FIFO_ENABLE;
  hsram4.Init.NBLSetupTime = 0;
  hsram4.Init.PageSize = FMC_PAGE_SIZE_NONE;
  hsram4.Init.MaxChipSelectPulse = DISABLE;
  /* Timing */
  Timing.AddressSetupTime = 4;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 10;
  Timing.DataHoldTime = 0;
  Timing.BusTurnAroundDuration = 2;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FMC_ACCESS_MODE_A;
  /* ExtTiming */

  if (HAL_SRAM_Init(&hsram4, &Timing, NULL) != HAL_OK)
  {
    Error_Handler( );
  }

  /* USER CODE BEGIN FMC_Init 2 */

  /* USER CODE END FMC_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, WD_SET_Pin|WDI_Output_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, Wiz_Reset7_Pin|Wiz_Reset8_Pin|Wiz_Reset9_Pin|Wiz_Reset1_Pin
                          |Wiz_Reset10_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, Wiz_Reset2_Pin|Wiz_Reset3_Pin|DBG_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, Wiz_Reset4_Pin|Wiz_Reset5_Pin|Wiz_Reset6_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : WD_SET_Pin WDI_Output_Pin */
  GPIO_InitStruct.Pin = WD_SET_Pin|WDI_Output_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : SRAM_ERR_Pin */
  GPIO_InitStruct.Pin = SRAM_ERR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(SRAM_ERR_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : WDO_Input_Pin */
  GPIO_InitStruct.Pin = WDO_Input_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(WDO_Input_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : Wiz_Reset7_Pin Wiz_Reset8_Pin Wiz_Reset9_Pin Wiz_Reset1_Pin
                           Wiz_Reset10_Pin */
  GPIO_InitStruct.Pin = Wiz_Reset7_Pin|Wiz_Reset8_Pin|Wiz_Reset9_Pin|Wiz_Reset1_Pin
                          |Wiz_Reset10_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pins : Wiz_Reset2_Pin Wiz_Reset3_Pin DBG_LED_Pin */
  GPIO_InitStruct.Pin = Wiz_Reset2_Pin|Wiz_Reset3_Pin|DBG_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : Wiz_Reset4_Pin Wiz_Reset5_Pin Wiz_Reset6_Pin */
  GPIO_InitStruct.Pin = Wiz_Reset4_Pin|Wiz_Reset5_Pin|Wiz_Reset6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/**
  * @brief Retargets the C library printf function to the LPUART.
  */
int __io_putchar(int ch)
{
  /* Write a character to the LPUART1 and Wait until it is sent */
  HAL_UART_Transmit(&hlpuart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return ch;
}

void Display_Config(void)
{

	uint32_t calc = HAL_CRC_Calculate(&hcrc, (uint32_t*)FlashConfig, 11);

    if (FlashConfig->crc != calc) {
        printf("\r\n[!] CRC ERROR: Configuration is invalid or empty.\r\n");
        return;
    }

    printf("\r\n--- Active Configuration ---\r\n");
    printf("ID: %lu | Calib: %.3f\r\n", FlashConfig->config_id, FlashConfig->calibration_value);
    printf("Name: %s | Updates: %lu\r\n", FlashConfig->device_name, FlashConfig->update_count);
    printf("CRC: 0x%08lX (Verified)\r\n", FlashConfig->crc);
}


HAL_StatusTypeDef Update_And_Save_Config(float new_calib, uint32_t new_id)
{
    Config_t temp_buffer;
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PageError;
    HAL_StatusTypeDef status;

    // 1. Prepare new data in RAM
    temp_buffer.config_id = new_id;
    temp_buffer.calibration_value = new_calib;
    temp_buffer.update_count = FlashConfig->update_count + 1;
    strncpy(temp_buffer.device_name, "U5_CRITICAL", 16);
    memset(temp_buffer.padding, 0, sizeof(temp_buffer.padding));

    // 2. Compute Hardware CRC
    temp_buffer.crc = HAL_CRC_Calculate(&hcrc, (uint32_t*)&temp_buffer, 11);

    // 3. Flash Operations
    HAL_FLASH_Unlock();
    __disable_irq(); // Safety for critical write

    EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.Banks     = FLASH_BANK_2;
    EraseInitStruct.Page      = 255;
    EraseInitStruct.NbPages   = 1;

    if (HAL_FLASHEx_Erase(&EraseInitStruct, &PageError) != HAL_OK) {
        __enable_irq();
        HAL_FLASH_Lock();
        return HAL_ERROR;
    }

    // 4. Program in 16-byte chunks (3 blocks for 48 bytes)
    uint32_t *data_ptr = (uint32_t *)&temp_buffer;
    for (uint32_t i = 0; i < sizeof(Config_t); i += 16) {
        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_QUADWORD, CONFIG_ADDR + i, (uint32_t)(data_ptr + (i/4)));
        if (status != HAL_OK) break;
    }

    if (status == HAL_OK)
    {
		/* Standard ARM Barriers for Memory Integrity */
		__DSB(); // Data Synchronization Barrier: Ensures flash write is complete
		__ISB(); // Instruction Synchronization Barrier: Flushes the CPU pipeline
    }

    __enable_irq();
    HAL_FLASH_Lock();
    return status;
}

void NM_Init()
{	//Wiznet Interface
	//FMC_A15..0 address bus//FMC_A15..0 data bus//FMC_NOE=RD //FMC_NWE=WR
	//FMC_NE1= CS for Wiz1 to Wiz8 based on A15,A14 & A13
	//Wiz1 0x6000 0000 //Wiz2  0x6001 0000//Wiz3 0x6000 8000 //Wiz4  0x6001 8000
	//Wiz5  0x6000 4000 //Wiz6  0x6001 4000 //Wiz7  0x6000 C000 //Wiz8  0x6001 C000
	//FMC_NE2= CS for SRAM //0x6400 0000
	//FMC_NE3= CS for Wiz9 //0x6800 0000
	//FMC_NE3= CS for Wiz10 //0x6C00 0000

	//Reset sequencing for wiznet // reset pin is different to all modules
	HAL_GPIO_WritePin(GPIOF, Wiz_Reset7_Pin|Wiz_Reset8_Pin|Wiz_Reset9_Pin|Wiz_Reset1_Pin|Wiz_Reset10_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, Wiz_Reset2_Pin|Wiz_Reset3_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOD, Wiz_Reset4_Pin|Wiz_Reset5_Pin|Wiz_Reset6_Pin, GPIO_PIN_RESET);
	HAL_Delay(100);
	HAL_GPIO_WritePin(GPIOF, Wiz_Reset7_Pin|Wiz_Reset8_Pin|Wiz_Reset9_Pin|Wiz_Reset1_Pin|Wiz_Reset10_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB, Wiz_Reset2_Pin|Wiz_Reset3_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, Wiz_Reset4_Pin|Wiz_Reset5_Pin|Wiz_Reset6_Pin, GPIO_PIN_SET);
	HAL_Delay(100);

	// Reading Identification Registers of all Wiznet Module
	for(uint8_t module=1; module<11; module++)
	{
		printf("Module-%u IDR:%#X\r\n",module, getIDR(module));
	}

	uint8_t gwaddr[4] = {0,0,0,0};
	for(uint8_t module=1; module<11; module++)
	{
		Eth_set_gateway(module,gwaddr);
	}

	uint8_t subr[4]= {255,0,0,0};
	for(uint8_t module=1; module<11; module++)
	{
	   Eth_set_subnetmask(module, subr);
	}

	uint8_t sipr1[4]  = {10, 36, 1, 240} ;
	uint8_t sipr2[4]  = {10, 36, 1, 241} ;
	uint8_t sipr3[4]  = {10, 36, 1, 242} ;
	uint8_t sipr4[4]  = {10, 36, 1, 243} ;
	uint8_t sipr5[4]  = {10, 36, 1, 244} ;
	uint8_t sipr6[4]  = {10, 36, 1, 245} ;
	uint8_t sipr7[4]  = {10, 36, 1, 246} ;
	uint8_t sipr8[4]  = {10, 36, 1, 247} ;
	uint8_t sipr9[4]  = {10, 36, 1, 248} ;
	uint8_t sipr10[4] = {10, 36, 1, 249} ;
	Eth_set_sourceIP(1, sipr1);
	Eth_set_sourceIP(2, sipr2);
	Eth_set_sourceIP(3, sipr3);
	Eth_set_sourceIP(4, sipr4);
	Eth_set_sourceIP(5, sipr5);
	Eth_set_sourceIP(6, sipr6);
	Eth_set_sourceIP(7, sipr7);
	Eth_set_sourceIP(8, sipr8);
	Eth_set_sourceIP(9, sipr9);
	Eth_set_sourceIP(10, sipr10);

	//set HW Address
	uint8_t shar1[6]  = {0x00,0x08,sipr1[0],sipr1[1],sipr1[2],sipr1[3]};
	uint8_t shar2[6]  = {0x00,0x08,sipr2[0],sipr2[1],sipr2[2],sipr2[3]};
	uint8_t shar3[6]  = {0x00,0x08,sipr3[0],sipr3[1],sipr3[2],sipr3[3]};
	uint8_t shar4[6]  = {0x00,0x08,sipr4[0],sipr4[1],sipr4[2],sipr4[3]};
	uint8_t shar5[6]  = {0x00,0x08,sipr5[0],sipr5[1],sipr5[2],sipr5[3]};
	uint8_t shar6[6]  = {0x00,0x08,sipr6[0],sipr6[1],sipr6[2],sipr6[3]};
	uint8_t shar7[6]  = {0x00,0x08,sipr7[0],sipr7[1],sipr7[2],sipr7[3]};
	uint8_t shar8[6]  = {0x00,0x08,sipr8[0],sipr8[1],sipr8[2],sipr8[3]};
	uint8_t shar9[6]  = {0x00,0x08,sipr9[0],sipr9[1],sipr9[2],sipr9[3]};
	uint8_t shar10[6] = {0x00,0x08,sipr10[0],sipr10[1],sipr10[2],sipr10[3]};
	Eth_set_MACaddress(1, shar1);
	Eth_set_MACaddress(2, shar2);
	Eth_set_MACaddress(3, shar3);
	Eth_set_MACaddress(4, shar4);
	Eth_set_MACaddress(5, shar5);
	Eth_set_MACaddress(6, shar6);
	Eth_set_MACaddress(7, shar7);
	Eth_set_MACaddress(8, shar8);
	Eth_set_MACaddress(9, shar9);
	Eth_set_MACaddress(10, shar10);


	for(uint8_t module=1; module<=10; module++)
	{
		//140 ms Retransmission Timeout-period
		// 3 Retransmission Retry-Count
		Eth_set_retry_param(module, 1400,3);
	}

	for(uint8_t module=1; module<=10; module++)
	{
		for(uint8_t sock=0; sock<8; sock++)
		{
			Eth_Sock_setTMSReg(module, sock, 8);//set 8KB transmit mem
			Eth_Sock_setRMSReg(module, sock, 8);//set 8KB recv mem
		}
	}

	for(uint8_t module=1; module<=10; module++)
	{
		Eth_setMTYPER(module, 0x00FF);//MB0 to MB7 are set as TX memory. MB8 to MB15 are set as Rx memory
	}

	// TCP Server Socket 1-5
	for(uint8_t module_no=1;module_no<=5;module_no++)
	{
		for(uint8_t sock_no=0;sock_no<8;sock_no++)
		{
			/*Close any open session*/
			Eth_sock_disconnect(module_no, sock_no);
			Eth_Sock_close(module_no, sock_no);

			/*Initialize Socket go in Listen mode*/
			Eth_Sock_Init(module_no, sock_no,Sn_MR_TCP,(3000 + (sock_no*1000)),(SF_TCP_NODELAY)); // assign port numbers as 3000, 4000, 5000 ....10000

			Eth_Sock_Listen(module_no, sock_no);
		}
	}

	//TCP Client Socket 6-10
	uint8_t tcp_server_addr[4];
	int8_t connect_status[10][8];
	tcp_server_addr[0]=10;//specific to RTSD building
	tcp_server_addr[1]=36;
	tcp_server_addr[0]=1;

	for(uint8_t module_no=6;module_no<=10;module_no++)
	{
		for(uint8_t sock_no=0;sock_no<8;sock_no++)
		{
			/*Close any open session*/
			Eth_sock_disconnect(module_no, sock_no);
			Eth_Sock_close(module_no, sock_no);

			/*Initialize Socket*/
			Eth_Sock_Init(module_no, sock_no,Sn_MR_TCP,(3000 + (sock_no*1000)),(SF_TCP_NODELAY)); // assign port numbers as 3000, 4000, 5000 ....10000

			tcp_server_addr[3]= 240 + module_no - 6 ;//connect to first 5 modules i.e 10.36.1.240, 241 242 243 244
			/*Try to connect Socket*/
			connect_status[module_no-1][sock_no]=Eth_sock_connect(module_no, sock_no, tcp_server_addr, (3000 + (sock_no*1000)));
			printf("Module-%u, Sock-%u connect_status = %i \r\n",module_no,sock_no,connect_status[module_no-1][sock_no]);
		}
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
