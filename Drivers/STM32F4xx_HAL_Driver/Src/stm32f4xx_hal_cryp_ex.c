/**
  ******************************************************************************
  * @file    stm32f4xx_hal__ex.c
  * @author  MCD Application Team
  * @brief   Extended  HAL module driver
  *          This file provides firmware functions to manage the following
  *          functionalities of  extension peripheral:
  *           + Extended  processing functions
  *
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
  @verbatim
  ==============================================================================
                     ##### How to use this driver #####
  ==============================================================================
    [..]
    The  extension HAL driver can be used as follows:
    (#)After -GCM or -CCM  Ention/Detion user can start following API
       to get the  authentication messages :
      (##) HAL_Ex_GCM_GenerateAuthTAG
      (##) HAL_Ex_CCM_GenerateAuthTAG

  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */
#if defined ()  || defined ()
#if defined (_CR_ALGOMODE__GCM)|| defined ()
/** @defgroup Ex Ex
  * @brief  Extension HAL module driver.
  * @{
  */


#ifdef HAL__MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @addtogroup Ex_Private_Defines
  * @{
  */
#if defined()
#define _PHASE_INIT                              0x00000000U             /*!< GCM/GMAC (or CCM) init phase */
#define _PHASE_HEADER                            _CR_GCMPH_0          /*!< GCM/GMAC or CCM header phase */
#define _PHASE_PAYLOAD                           _CR_GCMPH_1          /*!< GCM(/CCM) payload phase   */
#define _PHASE_FINAL                             _CR_GCMPH            /*!< GCM/GMAC or CCM  final phase  */

#define _OPERATINGMODE_ENT                   0x00000000U             /*!< Ention mode   */
#define _OPERATINGMODE_KEYDERIVATION             _CR_MODE_0           /*!< Key derivation mode  only used when performing ECB and CBC detions  */
#define _OPERATINGMODE_DET                   _CR_MODE_1           /*!< Detion       */
#define _OPERATINGMODE_KEYDERIVATION_DET     _CR_MODE             /*!< Key derivation and detion only used when performing ECB and CBC detions  */

#else /*  */

#define _PHASE_INIT                 0x00000000U
#define _PHASE_HEADER               _CR_GCM_CCMPH_0
#define _PHASE_PAYLOAD              _CR_GCM_CCMPH_1
#define _PHASE_FINAL                _CR_GCM_CCMPH

#define _OPERATINGMODE_ENT      0x00000000U
#define _OPERATINGMODE_DET      _CR_ALGODIR
#endif /* End  or  */

#define  Ex_PHASE_PROCESS       0x02U     /*!<  peripheral is in processing phase */
#define  Ex_PHASE_FINAL         0x03U     /*!<  peripheral is in final phase this is relevant only with CCM and GCM modes */

/*  CTR0 information to use in CCM algorithm */
#define _CCM_CTR0_0            0x07FFFFFFU
#define _CCM_CTR0_3            0xFFFFFF00U


/**
  * @}
  */

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/


/* Exported functions---------------------------------------------------------*/
/** @addtogroup Ex_Exported_Functions
  * @{
  */

/** @defgroup Ex_Exported_Functions_Group1 Extended  processing functions
  *  @brief   Extended processing functions.
  *
@verbatim
  ==============================================================================
              ##### Extended  processing functions #####
  ==============================================================================
    [..]  This section provides functions allowing to generate the authentication
          TAG in Polling mode
      (#)HAL_Ex_GCM_GenerateAuthTAG
      (#)HAL_Ex_CCM_GenerateAuthTAG
         they should be used after Ent/Det operation.

@endverbatim
  * @{
  */


/**
  * @brief  generate the GCM authentication TAG.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  AuthTag: Pointer to the authentication buffer
  * @param  Timeout: Timeout duration
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_Ex_GCM_GenerateAuthTAG(_HandleTypeDef *h, uint32_t *AuthTag, uint32_t Timeout)
{
  uint32_t tickstart;
  /* Assume first Init.HeaderSize is in words */
  uint64_t headerlength = (uint64_t)(h->Init.HeaderSize) * 32U; /* Header length in bits */
  uint64_t inputlength = (uint64_t)h->SizesSum * 8U; /* Input length in bits */
  uint32_t tagaddr = (uint32_t)AuthTag;

  /* Correct headerlength if Init.HeaderSize is actually in bytes */
  if (h->Init.HeaderWidthUnit == _HEADERWIDTHUNIT_BYTE)
  {
    headerlength /= 4U;
  }

  if (h->State == HAL__STATE_READY)
  {
    /* Process locked */
    __HAL_LOCK(h);

    /* Change the  peripheral state */
    h->State = HAL__STATE_BUSY;

    /* Check if initialization phase has already been performed */
    if (h->Phase == Ex_PHASE_PROCESS)
    {
      /* Change the  phase */
      h->Phase = Ex_PHASE_FINAL;
    }
    else /* Initialization phase has not been performed*/
    {
      /* Disable the Peripheral */
      __HAL__DISABLE(h);

      /* Sequence error code field */
      h->ErrorCode |= HAL__ERROR_AUTH_TAG_SEQUENCE;

      /* Change the  peripheral state */
      h->State = HAL__STATE_READY;

      /* Process unlocked */
      __HAL_UNLOCK(h);
      return HAL_ERROR;
    }

#if defined()

    /* Disable  to start the final phase */
    __HAL__DISABLE(h);

    /* Select final phase */
    MODIFY_REG(h->Instance->CR, _CR_GCM_CCMPH, _PHASE_FINAL);

    /*ALGODIR bit must be set to '0'.*/
    h->Instance->CR &=  ~_CR_ALGODIR;

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /* Write the number of bits in header (64 bits) followed by the number of bits
    in the payload */
    if (h->Init.DataType == _DATATYPE_1B)
    {
      h->Instance->DIN = 0U;
      h->Instance->DIN = __RBIT((uint32_t)(headerlength));
      h->Instance->DIN = 0U;
      h->Instance->DIN = __RBIT((uint32_t)(inputlength));
    }
    else if (h->Init.DataType == _DATATYPE_8B)
    {
      h->Instance->DIN = 0U;
      h->Instance->DIN = __REV((uint32_t)(headerlength));
      h->Instance->DIN = 0U;
      h->Instance->DIN = __REV((uint32_t)(inputlength));
    }
    else if (h->Init.DataType == _DATATYPE_16B)
    {
      h->Instance->DIN = 0U;
      h->Instance->DIN = __ROR((uint32_t)headerlength, 16U);
      h->Instance->DIN = 0U;
      h->Instance->DIN = __ROR((uint32_t)inputlength, 16U);
    }
    else if (h->Init.DataType == _DATATYPE_32B)
    {
      h->Instance->DIN = 0U;
      h->Instance->DIN = (uint32_t)(headerlength);
      h->Instance->DIN = 0U;
      h->Instance->DIN = (uint32_t)(inputlength);
    }
    else
    {
      /* Nothing to do */
    }

    /* Wait for OFNE flag to be raised */
    tickstart = HAL_GetTick();
    while (HAL_IS_BIT_CLR(h->Instance->SR, _FLAG_OFNE))
    {
      /* Check for the Timeout */
      if (Timeout != HAL_MAX_DELAY)
      {
        if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
        {
          /* Disable the  Peripheral Clock */
          __HAL__DISABLE(h);

          /* Change state */
          h->ErrorCode |= HAL__ERROR_TIMEOUT;
          h->State = HAL__STATE_READY;

          /* Process unlocked */
          __HAL_UNLOCK(h);
          return HAL_ERROR;
        }
      }
    }

    /* Read the authentication TAG in the output FIFO */
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;

#else /* */

    /* Select final phase */
    MODIFY_REG(h->Instance->CR, _CR_GCMPH, _PHASE_FINAL);

    /* Write the number of bits in header (64 bits) followed by the number of bits
    in the payload */
    if (h->Init.DataType == _DATATYPE_1B)
    {
      h->Instance->DINR = 0U;
      h->Instance->DINR = __RBIT((uint32_t)(headerlength));
      h->Instance->DINR = 0U;
      h->Instance->DINR = __RBIT((uint32_t)(inputlength));
    }
    else if (h->Init.DataType == _DATATYPE_8B)
    {
      h->Instance->DINR = 0U;
      h->Instance->DINR = __REV((uint32_t)(headerlength));
      h->Instance->DINR = 0U;
      h->Instance->DINR = __REV((uint32_t)(inputlength));
    }
    else if (h->Init.DataType == _DATATYPE_16B)
    {
      h->Instance->DINR = 0U;
      h->Instance->DINR = __ROR((uint32_t)headerlength, 16U);
      h->Instance->DINR = 0U;
      h->Instance->DINR = __ROR((uint32_t)inputlength, 16U);
    }
    else if (h->Init.DataType == _DATATYPE_32B)
    {
      h->Instance->DINR = 0U;
      h->Instance->DINR = (uint32_t)(headerlength);
      h->Instance->DINR = 0U;
      h->Instance->DINR = (uint32_t)(inputlength);
    }
    else
    {
      /* Nothing to do */
    }
    /* Wait for CCF flag to be raised */
    tickstart = HAL_GetTick();
    while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF))
    {
      /* Check for the Timeout */
      if (Timeout != HAL_MAX_DELAY)
      {
        if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
        {
          /* Disable the  peripheral clock */
          __HAL__DISABLE(h);

          /* Change state */
          h->ErrorCode |= HAL__ERROR_TIMEOUT;
          h->State = HAL__STATE_READY;

          /* Process unlocked */
          __HAL_UNLOCK(h);
          return HAL_ERROR;
        }
      }
    }

    /* Read the authentication TAG in the output FIFO */
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;

    /* Clear CCF flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

#endif /* End  or  */

    /* Disable the peripheral */
    __HAL__DISABLE(h);

    /* Change the  peripheral state */
    h->State = HAL__STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(h);
  }
  else
  {
    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
    return HAL_ERROR;
  }
  /* Return function status */
  return HAL_OK;
}

/**
  * @brief   CCM Authentication TAG generation.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  AuthTag: Pointer to the authentication buffer
  * @param  Timeout: Timeout duration
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_Ex_CCM_GenerateAuthTAG(_HandleTypeDef *h, uint32_t *AuthTag, uint32_t Timeout)
{
  uint32_t tagaddr = (uint32_t)AuthTag;
  uint32_t ctr0 [4] = {0};
  uint32_t ctr0addr = (uint32_t)ctr0;
  uint32_t tickstart;

  if (h->State == HAL__STATE_READY)
  {
    /* Process locked */
    __HAL_LOCK(h);

    /* Change the  peripheral state */
    h->State = HAL__STATE_BUSY;

    /* Check if initialization phase has already been performed */
    if (h->Phase == Ex_PHASE_PROCESS)
    {
      /* Change the  phase */
      h->Phase = Ex_PHASE_FINAL;
    }
    else /* Initialization phase has not been performed*/
    {
      /* Disable the peripheral */
      __HAL__DISABLE(h);

      /* Sequence error code field */
      h->ErrorCode |= HAL__ERROR_AUTH_TAG_SEQUENCE;

      /* Change the  peripheral state */
      h->State = HAL__STATE_READY;

      /* Process unlocked */
      __HAL_UNLOCK(h);
      return HAL_ERROR;
    }

#if defined()

    /* Disable  to start the final phase */
    __HAL__DISABLE(h);

    /* Select final phase & ALGODIR bit must be set to '0'. */
    MODIFY_REG(h->Instance->CR, _CR_GCM_CCMPH | _CR_ALGODIR, _PHASE_FINAL | _OPERATINGMODE_ENT);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /* Write the counter block in the IN FIFO, CTR0 information from B0
    data has to be swapped according to the DATATYPE*/
    ctr0[0] = (h->Init.B0[0]) & _CCM_CTR0_0;
    ctr0[1] = h->Init.B0[1];
    ctr0[2] = h->Init.B0[2];
    ctr0[3] = h->Init.B0[3] &  _CCM_CTR0_3;

    if (h->Init.DataType == _DATATYPE_8B)
    {
      h->Instance->DIN = __REV(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DIN = __REV(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DIN = __REV(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DIN = __REV(*(uint32_t *)(ctr0addr));
    }
    else if (h->Init.DataType == _DATATYPE_16B)
    {
      h->Instance->DIN = __ROR(*(uint32_t *)(ctr0addr), 16U);
      ctr0addr += 4U;
      h->Instance->DIN = __ROR(*(uint32_t *)(ctr0addr), 16U);
      ctr0addr += 4U;
      h->Instance->DIN = __ROR(*(uint32_t *)(ctr0addr), 16U);
      ctr0addr += 4U;
      h->Instance->DIN = __ROR(*(uint32_t *)(ctr0addr), 16U);
    }
    else if (h->Init.DataType == _DATATYPE_1B)
    {
      h->Instance->DIN = __RBIT(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DIN = __RBIT(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DIN = __RBIT(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DIN = __RBIT(*(uint32_t *)(ctr0addr));
    }
    else
    {
      h->Instance->DIN = *(uint32_t *)(ctr0addr);
      ctr0addr += 4U;
      h->Instance->DIN = *(uint32_t *)(ctr0addr);
      ctr0addr += 4U;
      h->Instance->DIN = *(uint32_t *)(ctr0addr);
      ctr0addr += 4U;
      h->Instance->DIN = *(uint32_t *)(ctr0addr);
    }
    /* Wait for OFNE flag to be raised */
    tickstart = HAL_GetTick();
    while (HAL_IS_BIT_CLR(h->Instance->SR, _FLAG_OFNE))
    {
      /* Check for the Timeout */
      if (Timeout != HAL_MAX_DELAY)
      {
        if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
        {
          /* Disable the  peripheral Clock */
          __HAL__DISABLE(h);

          /* Change state */
          h->ErrorCode |= HAL__ERROR_TIMEOUT;
          h->State = HAL__STATE_READY;

          /* Process unlocked */
          __HAL_UNLOCK(h);
          return HAL_ERROR;
        }
      }
    }

    /* Read the Auth TAG in the IN FIFO */
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUT;

#else /*  */

    /* Select final phase */
    MODIFY_REG(h->Instance->CR, _CR_GCMPH, _PHASE_FINAL);

    /* Write the counter block in the IN FIFO, CTR0 information from B0
    data has to be swapped according to the DATATYPE*/
    if (h->Init.DataType == _DATATYPE_8B)
    {
      ctr0[0] = (__REV(h->Init.B0[0]) & _CCM_CTR0_0);
      ctr0[1] = __REV(h->Init.B0[1]);
      ctr0[2] = __REV(h->Init.B0[2]);
      ctr0[3] = (__REV(h->Init.B0[3])& _CCM_CTR0_3);

      h->Instance->DINR = __REV(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DINR = __REV(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DINR = __REV(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DINR = __REV(*(uint32_t *)(ctr0addr));
    }
    else if (h->Init.DataType == _DATATYPE_16B)
    {
      ctr0[0] = (__ROR((h->Init.B0[0]), 16U)& _CCM_CTR0_0);
      ctr0[1] =   __ROR((h->Init.B0[1]), 16U);
      ctr0[2] =   __ROR((h->Init.B0[2]), 16U);
      ctr0[3] = (__ROR((h->Init.B0[3]), 16U)& _CCM_CTR0_3);

      h->Instance->DINR = __ROR(*(uint32_t *)(ctr0addr), 16U);
      ctr0addr += 4U;
      h->Instance->DINR = __ROR(*(uint32_t *)(ctr0addr), 16U);
      ctr0addr += 4U;
      h->Instance->DINR = __ROR(*(uint32_t *)(ctr0addr), 16U);
      ctr0addr += 4U;
      h->Instance->DINR = __ROR(*(uint32_t *)(ctr0addr), 16U);
    }
    else if (h->Init.DataType == _DATATYPE_1B)
    {
      ctr0[0] = (__RBIT(h->Init.B0[0])& _CCM_CTR0_0);
      ctr0[1] = __RBIT(h->Init.B0[1]);
      ctr0[2] = __RBIT(h->Init.B0[2]);
      ctr0[3] = (__RBIT(h->Init.B0[3])& _CCM_CTR0_3);

      h->Instance->DINR = __RBIT(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DINR = __RBIT(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DINR = __RBIT(*(uint32_t *)(ctr0addr));
      ctr0addr += 4U;
      h->Instance->DINR = __RBIT(*(uint32_t *)(ctr0addr));
    }
    else
    {
      ctr0[0] = (h->Init.B0[0]) & _CCM_CTR0_0;
      ctr0[1] = h->Init.B0[1];
      ctr0[2] = h->Init.B0[2];
      ctr0[3] = h->Init.B0[3] &  _CCM_CTR0_3;

      h->Instance->DINR = *(uint32_t *)(ctr0addr);
      ctr0addr += 4U;
      h->Instance->DINR = *(uint32_t *)(ctr0addr);
      ctr0addr += 4U;
      h->Instance->DINR = *(uint32_t *)(ctr0addr);
      ctr0addr += 4U;
      h->Instance->DINR = *(uint32_t *)(ctr0addr);
    }

    /* Wait for CCF flag to be raised */
    tickstart = HAL_GetTick();
    while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF))
    {
      /* Check for the Timeout */
      if (Timeout != HAL_MAX_DELAY)
      {
        if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
        {
          /* Disable the  peripheral Clock */
          __HAL__DISABLE(h);

          /* Change state */
          h->ErrorCode |= HAL__ERROR_TIMEOUT;
          h->State = HAL__STATE_READY;

          /* Process unlocked */
          __HAL_UNLOCK(h);
          return HAL_ERROR;
        }
      }
    }

    /* Read the authentication TAG in the output FIFO */
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;
    tagaddr += 4U;
    *(uint32_t *)(tagaddr) = h->Instance->DOUTR;

    /* Clear CCF Flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

#endif /* End of  ||  */

    /* Change the  peripheral state */
    h->State = HAL__STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(h);

    /* Disable   */
    __HAL__DISABLE(h);
  }
  else
  {
    /* Busy error code field */
    h->ErrorCode = HAL__ERROR_BUSY;
    return HAL_ERROR;
  }
  /* Return function status */
  return HAL_OK;
}

/**
  * @}
  */

#if defined ()
/** @defgroup Ex_Exported_Functions_Group2 Key Derivation functions
  *  @brief   AutoKeyDerivation functions
  *
@verbatim
  ==============================================================================
              ##### Key Derivation functions #####
  ==============================================================================
    [..]  This section provides functions allowing to Enable or Disable the
          the AutoKeyDerivation parameter in _HandleTypeDef structure
          These function are allowed only in Tiny IP.

@endverbatim
  * @{
  */

/**
  * @brief   enable key derivation functions
  * @param  h: pointer to a _HandleTypeDef structure.
  * @retval None
  */
void  HAL_Ex_EnableAutoKeyDerivation(_HandleTypeDef *h)
{
  if (h->State == HAL__STATE_READY)
  {
    h->AutoKeyDerivation = ENABLE;
  }
  else
  {
    /* Busy error code field */
    h->ErrorCode = HAL__ERROR_BUSY;
  }
}
/**
  * @brief   disable key derivation functions
  * @param  h: pointer to a _HandleTypeDef structure.
  * @retval None
  */
void  HAL_Ex_DisableAutoKeyDerivation(_HandleTypeDef *h)
{
  if (h->State == HAL__STATE_READY)
  {
    h->AutoKeyDerivation = DISABLE;
  }
  else
  {
    /* Busy error code field */
    h->ErrorCode = HAL__ERROR_BUSY;
  }
}

/**
  * @}
  */
#endif /*  or GCM CCM defined*/
#endif /*  */
#endif /* HAL__MODULE_ENABLED */

/**
  * @}
  */
#endif /* Tiny or */
/**
  * @}
  */

/**
  * @}
  */

