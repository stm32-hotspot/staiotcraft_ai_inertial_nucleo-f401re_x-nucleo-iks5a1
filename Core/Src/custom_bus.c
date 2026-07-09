/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : custom_bus.c
  * @brief          : source file for the BSP BUS IO driver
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
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "../Inc/custom_bus.h"

#ifdef HAL_I2C_MODULE_ENABLED

HAL_StatusTypeDef MX_I2C1_Init(I2C_HandleTypeDef* hi2c);

I2C_HandleTypeDef hi2c1;

static uint32_t I2C1InitCounter = 0U;

static void I2C1_MspInit(I2C_HandleTypeDef* hi2c);
static void I2C1_MspDeInit(I2C_HandleTypeDef* hi2c);
static void I2C1_BusRecover(void);

int32_t BSP_I2C1_Init(void)
{
  int32_t ret = BSP_ERROR_NONE;

  hi2c1.Instance = I2C1;

  if (I2C1InitCounter == 0U)
  {
    if (HAL_I2C_GetState(&hi2c1) == HAL_I2C_STATE_RESET)
    {
      I2C1_MspInit(&hi2c1);
      if (MX_I2C1_Init(&hi2c1) != HAL_OK)
      {
        ret = BSP_ERROR_BUS_FAILURE;
      }
      else
      {
        I2C1InitCounter = 1U;
      }
    }
    else
    {
      I2C1InitCounter = 1U;
    }
  }
  else
  {
    I2C1InitCounter++;
  }

  return ret;
}

int32_t BSP_I2C1_DeInit(void)
{
  int32_t ret = BSP_ERROR_BUS_FAILURE;

  if (I2C1InitCounter > 0U)
  {
    if (--I2C1InitCounter == 0U)
    {
      I2C1_MspDeInit(&hi2c1);
      if (HAL_I2C_DeInit(&hi2c1) == HAL_OK)
      {
        ret = BSP_ERROR_NONE;
      }
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  return ret;
}

int32_t BSP_I2C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Read(&hi2c1, DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length, BUS_I2C1_POLL_TIMEOUT) != HAL_OK)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  return BSP_ERROR_NONE;
}

int32_t BSP_I2C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Write(&hi2c1, DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length, BUS_I2C1_POLL_TIMEOUT) != HAL_OK)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  return BSP_ERROR_NONE;
}

int32_t BSP_GetTick(void)
{
  return HAL_GetTick();
}

HAL_StatusTypeDef MX_I2C1_Init(I2C_HandleTypeDef* hi2c)
{
  hi2c->Instance = I2C1;
  hi2c->Init.ClockSpeed = BUS_I2C1_FREQUENCY;
  hi2c->Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c->Init.OwnAddress1 = 0;
  hi2c->Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c->Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c->Init.OwnAddress2 = 0;
  hi2c->Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c->Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

  return (HAL_I2C_Init(hi2c) == HAL_OK) ? HAL_OK : HAL_ERROR;
}

static void I2C1_MspInit(I2C_HandleTypeDef* hi2c)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  (void)hi2c;

  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_I2C1_CLK_ENABLE();

  I2C1_BusRecover();

  GPIO_InitStruct.Pin = BUS_I2C1_SCL_GPIO_PIN | BUS_I2C1_SDA_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = BUS_I2C1_SCL_GPIO_AF;
  HAL_GPIO_Init(BUS_I2C1_SCL_GPIO_PORT, &GPIO_InitStruct);
}

static void I2C1_MspDeInit(I2C_HandleTypeDef* hi2c)
{
  (void)hi2c;
  __HAL_RCC_I2C1_CLK_DISABLE();
  HAL_GPIO_DeInit(BUS_I2C1_SCL_GPIO_PORT, BUS_I2C1_SCL_GPIO_PIN | BUS_I2C1_SDA_GPIO_PIN);
}

static void I2C1_BusRecover(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  uint32_t i;

  GPIO_InitStruct.Pin = BUS_I2C1_SCL_GPIO_PIN | BUS_I2C1_SDA_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BUS_I2C1_SCL_GPIO_PORT, &GPIO_InitStruct);

  HAL_GPIO_WritePin(BUS_I2C1_SCL_GPIO_PORT, BUS_I2C1_SCL_GPIO_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(BUS_I2C1_SDA_GPIO_PORT, BUS_I2C1_SDA_GPIO_PIN, GPIO_PIN_SET);
  HAL_Delay(1);

  for (i = 0U; i < 9U; i++)
  {
    HAL_GPIO_WritePin(BUS_I2C1_SCL_GPIO_PORT, BUS_I2C1_SCL_GPIO_PIN, GPIO_PIN_RESET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(BUS_I2C1_SCL_GPIO_PORT, BUS_I2C1_SCL_GPIO_PIN, GPIO_PIN_SET);
    HAL_Delay(1);
  }

  /* Generate a STOP condition on the software-driven bus lines. */
  HAL_GPIO_WritePin(BUS_I2C1_SDA_GPIO_PORT, BUS_I2C1_SDA_GPIO_PIN, GPIO_PIN_RESET);
  HAL_Delay(1);
  HAL_GPIO_WritePin(BUS_I2C1_SCL_GPIO_PORT, BUS_I2C1_SCL_GPIO_PIN, GPIO_PIN_SET);
  HAL_Delay(1);
  HAL_GPIO_WritePin(BUS_I2C1_SDA_GPIO_PORT, BUS_I2C1_SDA_GPIO_PIN, GPIO_PIN_SET);
  HAL_Delay(1);
}

#else

I2C_HandleTypeDef hi2c1;

HAL_StatusTypeDef MX_I2C1_Init(I2C_HandleTypeDef* hi2c)
{
  (void)hi2c;
  return HAL_ERROR;
}

int32_t BSP_I2C1_Init(void)
{
  return BSP_ERROR_BUS_FAILURE;
}

int32_t BSP_I2C1_DeInit(void)
{
  return BSP_ERROR_NONE;
}

int32_t BSP_I2C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  (void)DevAddr;
  (void)Reg;
  (void)pData;
  (void)Length;
  return BSP_ERROR_BUS_FAILURE;
}

int32_t BSP_I2C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  (void)DevAddr;
  (void)Reg;
  (void)pData;
  (void)Length;
  return BSP_ERROR_BUS_FAILURE;
}

int32_t BSP_GetTick(void)
{
  return HAL_GetTick();
}

#endif
