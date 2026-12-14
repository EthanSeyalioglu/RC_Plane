/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */
#include "main.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_gpio.h"
/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(Transceiver_NSS_GPIO_Port, Transceiver_NSS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : Transceiver_BUSY_Pin */
  GPIO_InitStruct.Pin = Transceiver_BUSY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(Transceiver_BUSY_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Transceiver_NSS_Pin */
  GPIO_InitStruct.Pin = Transceiver_NSS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Transceiver_NSS_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */
transceiver_status_t transceiver_startup(void)
{
  HAL_GPIO_WritePin(GPIOA, Transceiver_NSS_Pin, GPIO_PIN_RESET);
  HAL_Delay(1);
  HAL_GPIO_WritePin(GPIOA, Transceiver_NSS_Pin, GPIO_PIN_SET);

  uint32_t start = HAL_GetTick();
  while (HAL_GPIO_ReadPin(GPIOA, Transceiver_BUSY_Pin) == GPIO_PIN_SET)
  {
    if (HAL_GetTick() - start > 100)
    {
      return TRANSCEIVER_STARTUP_FAIL;
    }
  }

  return TRANSCEIVER_OK;
}
/* USER CODE END 2 */
