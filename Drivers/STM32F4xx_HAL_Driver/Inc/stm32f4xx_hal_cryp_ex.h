/**
  ******************************************************************************
  * @file    stm32f4xx_hal__ex.h
  * @author  MCD Application Team
  * @brief   Header file of  HAL Extension module.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F4xx_HAL__EX_H
#define __STM32F4xx_HAL__EX_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup Ex
  * @{
  */
/* Exported types ------------------------------------------------------------*/
/** @defgroup Ex_Exported_Types Ex Exported types
  * @{
  */

/**
  * @}
  */
/* Exported constants --------------------------------------------------------*/
/** @defgroup Ex_Exported_Constants Ex Exported constants
  * @{
  */

/**
  * @}
  */

/* Private types -------------------------------------------------------------*/
/** @defgroup Ex_Private_Types Ex Private Types
  * @{
  */

/**
  * @}
  */

/* Private variables ---------------------------------------------------------*/
/** @defgroup Ex_Private_Variables Ex Private Variables
  * @{
  */

/**
  * @}
  */

/* Private constants ---------------------------------------------------------*/
/** @defgroup Ex_Private_Constants Ex Private Constants
  * @{
  */

/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup Ex_Private_Macros Ex Private Macros
  * @{
  */

/**
  * @}
 */

/* Private functions ---------------------------------------------------------*/
/** @defgroup Ex_Private_Functions Ex Private Functions
  * @{
  */

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup Ex_Exported_Functions Ex Exported Functions
  * @{
  */
#if defined () || defined ()
/** @addtogroup Ex_Exported_Functions_Group1
  * @{
  */
HAL_StatusTypeDef HAL_Ex_GCM_GenerateAuthTAG(_HandleTypeDef *h, uint32_t *AuthTag, uint32_t Timeout);
HAL_StatusTypeDef HAL_Ex_CCM_GenerateAuthTAG(_HandleTypeDef *h, uint32_t *AuthTag, uint32_t Timeout);
/**
  * @}
  */
#endif /* || */

#if defined ()
/** @addtogroup Ex_Exported_Functions_Group2
  * @{
  */
void  HAL_Ex_EnableAutoKeyDerivation(_HandleTypeDef *h);
void  HAL_Ex_DisableAutoKeyDerivation(_HandleTypeDef *h);
/**
  * @}
  */
#endif /*  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_HAL__EX_H */

