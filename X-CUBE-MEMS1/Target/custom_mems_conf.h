/**
  ******************************************************************************
  * @file    custom_mems_conf.h
  * @author  MEMS Software Solutions Team
  * @brief   This file contains definitions of the MEMS components bus interfaces for custom boards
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef CUSTOM_MEMS_CONF_H
#define CUSTOM_MEMS_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "main.h"
#include "custom_bus.h"
#include "custom_errno.h"

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

#define USE_CUSTOM_MOTION_SENSOR_ISM6HG256X_0     1U

#define CUSTOM_ISM6HG256X_0_I2C_Init BSP_I2C1_Init
#define CUSTOM_ISM6HG256X_0_I2C_DeInit BSP_I2C1_DeInit
#define CUSTOM_ISM6HG256X_0_I2C_ReadReg BSP_I2C1_ReadReg
#define CUSTOM_ISM6HG256X_0_I2C_WriteReg BSP_I2C1_WriteReg
#define CUSTOM_ISM6HG256X_0_I2C_ADDRESS 0xD4U

#define CUSTOM_ISM6HG256X_0_CS_PORT IKS5A1_ISM6HG256X_CS_GPIO_Port
#define CUSTOM_ISM6HG256X_0_CS_PIN IKS5A1_ISM6HG256X_CS_Pin

#ifdef __cplusplus
}
#endif

#endif /* CUSTOM_MEMS_CONF_H*/
