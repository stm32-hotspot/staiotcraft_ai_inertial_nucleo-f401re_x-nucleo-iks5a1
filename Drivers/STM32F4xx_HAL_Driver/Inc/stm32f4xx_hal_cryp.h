/**
  ******************************************************************************
  * @file    stm32f4xx_hal_.h
  * @author  MCD Application Team
  * @brief   Header file of  HAL module.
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
#ifndef __STM32F4xx_HAL__H
#define __STM32F4xx_HAL__H

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */
#if defined ()  || defined ()
/** @addtogroup 
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/** @defgroup _Exported_Types  Exported Types
  * @{
  */

/**
  * @brief  Init Structure definition
  */

typedef struct
{
  uint32_t DataType;                   /*!< 32-bit data, 16-bit data, 8-bit data or 1-bit string.
                                        This parameter can be a value of @ref _Data_Type */
  uint32_t KeySize;                    /*!< Used only in  mode : 128, 192 or 256 bit key length in 1.
                                        128 or 256 bit key length in Tiny This parameter can be a value of
                                        @ref _Key_Size */
  uint32_t *pKey;                      /*!< The key used for ention/detion */
  uint32_t *pInitVect;                 /*!< The initialization vector used also as initialization
                                         counter in CTR mode */
  uint32_t Algorithm;                  /*!<  DES/ TDES Algorithm ECB/CBC
                                         Algorithm ECB/CBC/CTR/GCM or CCM
                                        This parameter can be a value of @ref _Algorithm_Mode */
  uint32_t *Header;                    /*!< used only in  GCM and CCM Algorithm for authentication,
                                        GCM : also known as Additional Authentication Data
                                        CCM : named B1 composed of the associated data length and Associated Data. */
  uint32_t HeaderSize;                /*!< The size of header buffer in word  */
  uint32_t *B0;                       /*!< B0 is first authentication block used only  in  CCM mode */
  uint32_t DataWidthUnit;              /*!< Data With Unit, this parameter can be value of @ref _Data_Width_Unit*/
  uint32_t HeaderWidthUnit;            /*!< Header Width Unit, this parameter can be value of @ref _Header_Width_Unit*/
  uint32_t KeyIVConfigSkip;            /*!<  peripheral Key and IV configuration skip, to config Key and Initialization
                                           Vector only once and to skip configuration for consecutive processings.
                                           This parameter can be a value of @ref _Configuration_Skip */

} _ConfigTypeDef;


/**
  * @brief   State Structure definition
  */

typedef enum
{
  HAL__STATE_RESET             = 0x00U,  /*!<  not yet initialized or disabled  */
  HAL__STATE_READY             = 0x01U,  /*!<  initialized and ready for use    */
  HAL__STATE_BUSY              = 0x02U  /*!<  BUSY, internal processing is ongoing  */
} HAL__STATETypeDef;


/**
  * @brief   handle Structure definition
  */

typedef struct ___HandleTypeDef
{
#if defined ()
  _TypeDef                      *Instance;            /*!<  registers base address */
#else /* */
  _TypeDef                       *Instance;            /*!<  Register base address */
#endif /* End  or  */

  _ConfigTypeDef                Init;             /*!<  required parameters */

  FunctionalState                   AutoKeyDerivation;   /*!< Used only in Tiny to allows to bypass or not key write-up before detion.
                                                         This parameter can be a value of ENABLE/DISABLE */

  uint32_t                          *pInBuffPtr;  /*!< Pointer to  processing (ention, detion,...) buffer */

  uint32_t                          *pOutBuffPtr; /*!< Pointer to  processing (ention, detion,...) buffer */

  __IO uint16_t                     HeaderCount;   /*!< Counter of header data */

  __IO uint16_t                     InCount;      /*!< Counter of input data */

  __IO uint16_t                     OutCount;     /*!< Counter of output data */

  uint16_t                          Size;           /*!< length of input data in word */

  uint32_t                          Phase;            /*!<  peripheral phase */

  DMA_HandleTypeDef                 *hdmain;          /*!<  In DMA handle parameters */

  DMA_HandleTypeDef                 *hdmaout;         /*!<  Out DMA handle parameters */

  HAL_LockTypeDef                   Lock;             /*!<  locking object */

  __IO  HAL__STATETypeDef       State;            /*!<  peripheral state */

  __IO uint32_t                     ErrorCode;        /*!<  peripheral error code */

  uint32_t                          KeyIVConfig;      /*!<  peripheral Key and IV configuration flag, used when
                                                           configuration can be skipped */

  uint32_t                          SizesSum;         /*!< Sum of successive payloads lengths (in bytes), stored
                                                           for a single signature computation after several
                                                           messages processing */

#if (USE_HAL__REGISTER_CALLBACKS == 1)
  void (*InCpltCallback)(struct ___HandleTypeDef *h);      /*!<  Input FIFO transfer completed callback  */
  void (*OutCpltCallback)(struct ___HandleTypeDef *h);     /*!<  Output FIFO transfer completed callback */
  void (*ErrorCallback)(struct ___HandleTypeDef *h);       /*!<  Error callback */

  void (* MspInitCallback)(struct ___HandleTypeDef *h);    /*!<  Msp Init callback  */
  void (* MspDeInitCallback)(struct ___HandleTypeDef *h);  /*!<  Msp DeInit callback  */

#endif /* (USE_HAL__REGISTER_CALLBACKS) */
} _HandleTypeDef;


/**
  * @}
  */

#if (USE_HAL__REGISTER_CALLBACKS == 1)
/** @defgroup HAL__Callback_ID_enumeration_definition HAL  Callback ID enumeration definition
  * @brief  HAL  Callback ID enumeration definition
  * @{
  */
typedef enum
{
  HAL__INPUT_COMPLETE_CB_ID    = 0x01U,    /*!<  Input FIFO transfer completed callback ID */
  HAL__OUTPUT_COMPLETE_CB_ID   = 0x02U,    /*!<  Output FIFO transfer completed callback ID */
  HAL__ERROR_CB_ID             = 0x03U,    /*!<  Error callback ID           */

  HAL__MSPINIT_CB_ID        = 0x04U,    /*!<  MspInit callback ID         */
  HAL__MSPDEINIT_CB_ID      = 0x05U     /*!<  MspDeInit callback ID       */

} HAL__CallbackIDTypeDef;
/**
  * @}
  */

/** @defgroup HAL__Callback_pointer_definition HAL  Callback pointer definition
  * @brief  HAL  Callback pointer definition
  * @{
  */

typedef  void (*p_CallbackTypeDef)(_HandleTypeDef *h);    /*!< pointer to a common  callback function */

/**
  * @}
  */

#endif /* USE_HAL__REGISTER_CALLBACKS */

/* Exported constants --------------------------------------------------------*/
/** @defgroup _Exported_Constants  Exported Constants
  * @{
  */

/** @defgroup _Error_Definition    Error Definition
  * @{
  */
#define HAL__ERROR_NONE              0x00000000U  /*!< No error        */
#define HAL__ERROR_WRITE             0x00000001U  /*!< Write error     */
#define HAL__ERROR_READ              0x00000002U  /*!< Read error      */
#define HAL__ERROR_DMA               0x00000004U  /*!< DMA error       */
#define HAL__ERROR_BUSY              0x00000008U  /*!< Busy flag error */
#define HAL__ERROR_TIMEOUT           0x00000010U  /*!< Timeout error */
#define HAL__ERROR_NOT_SUPPORTED     0x00000020U  /*!< Not supported mode */
#define HAL__ERROR_AUTH_TAG_SEQUENCE 0x00000040U  /*!< Sequence are not respected only for GCM or CCM */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
#define  HAL__ERROR_INVALID_CALLBACK ((uint32_t)0x00000080U)    /*!< Invalid Callback error  */
#endif /* USE_HAL__REGISTER_CALLBACKS */
/**
  * @}
  */

/** @defgroup _Data_Width_Unit  Data Width Unit
  * @{
  */

#define _DATAWIDTHUNIT_WORD   0x00000000U  /*!< By default, size unit is word */
#define _DATAWIDTHUNIT_BYTE   0x00000001U  /*!< By default, size unit is word */

/**
  * @}
  */

/** @defgroup _Header_Width_Unit  Header Width Unit
  * @{
  */

#define _HEADERWIDTHUNIT_WORD   0x00000000U  /*!< By default, header size unit is word */
#define _HEADERWIDTHUNIT_BYTE   0x00000001U  /*!< By default, header size unit is byte */

/**
  * @}
  */

/** @defgroup _Algorithm_Mode  Algorithm Mode
  * @{
  */
#if defined()

#define _DES_ECB     _CR_ALGOMODE_DES_ECB
#define _DES_CBC     _CR_ALGOMODE_DES_CBC
#define _TDES_ECB    _CR_ALGOMODE_TDES_ECB
#define _TDES_CBC    _CR_ALGOMODE_TDES_CBC
#define __ECB     _CR_ALGOMODE__ECB
#define __CBC     _CR_ALGOMODE__CBC
#define __CTR     _CR_ALGOMODE__CTR
#if defined (_CR_ALGOMODE__GCM)
#define __GCM     _CR_ALGOMODE__GCM
#define __CCM     _CR_ALGOMODE__CCM
#endif /* GCM CCM defined*/
#else /* */
#define __ECB            0x00000000U                       /*!< Electronic codebook chaining algorithm                   */
#define __CBC            _CR_CHMOD_0                    /*!< Cipher block chaining algorithm                          */
#define __CTR            _CR_CHMOD_1                    /*!< Counter mode chaining algorithm                          */
#define __GCM_GMAC       (_CR_CHMOD_0 | _CR_CHMOD_1) /*!< Galois counter mode - Galois message authentication code */
#define __CCM            _CR_CHMOD_2                    /*!< Counter with Cipher Mode                                 */
#endif /* End  or  */

/**
  * @}
  */

/** @defgroup _Key_Size  Key Size
  * @{
  */
#if defined()
#define _KEYSIZE_128B         0x00000000U
#define _KEYSIZE_192B         _CR_KEYSIZE_0
#define _KEYSIZE_256B         _CR_KEYSIZE_1
#else /* */
#define _KEYSIZE_128B         0x00000000U          /*!< 128-bit long key */
#define _KEYSIZE_256B         _CR_KEYSIZE       /*!< 256-bit long key */
#endif /* End  or  */
/**
  * @}
  */

/** @defgroup _Data_Type  Data Type
  * @{
  */
#if defined()
#define _DATATYPE_32B         0x00000000U
#define _DATATYPE_16B         _CR_DATATYPE_0
#define _DATATYPE_8B          _CR_DATATYPE_1
#define _DATATYPE_1B          _CR_DATATYPE
#else /* */
#define _DATATYPE_32B         0x00000000U  /*!< 32-bit data type (no swapping)        */
#define _DATATYPE_16B         _CR_DATATYPE_0       /*!< 16-bit data type (half-word swapping) */
#define _DATATYPE_8B          _CR_DATATYPE_1       /*!< 8-bit data type (byte swapping)       */
#define _DATATYPE_1B          _CR_DATATYPE         /*!< 1-bit data type (bit swapping)        */
#endif /* End  or  */

/**
  * @}
  */

/** @defgroup _Interrupt   Interrupt
  * @{
  */
#if defined ()
#define _IT_INI       _IMSCR_INIM   /*!< Input FIFO Interrupt */
#define _IT_OUTI      _IMSCR_OUTIM  /*!< Output FIFO Interrupt */
#else /* */
#define _IT_CCFIE     _CR_CCFIE /*!< Computation Complete interrupt enable */
#define _IT_ERRIE     _CR_ERRIE /*!< Error interrupt enable                */
#define _IT_WRERR     _SR_WRERR  /*!< Write Error           */
#define _IT_RDERR     _SR_RDERR  /*!< Read Error            */
#define _IT_CCF       _SR_CCF    /*!< Computation completed */
#endif /* End  or  */

/**
  * @}
  */

/** @defgroup _Flags  Flags
  * @{
  */
#if defined ()
/* Flags in the SR register */
#define _FLAG_IFEM    _SR_IFEM  /*!< Input FIFO is empty */
#define _FLAG_IFNF    _SR_IFNF  /*!< Input FIFO is not Full */
#define _FLAG_OFNE    _SR_OFNE  /*!< Output FIFO is not empty */
#define _FLAG_OFFU    _SR_OFFU  /*!< Output FIFO is Full */
#define _FLAG_BUSY    _SR_BUSY  /*!< The  core is currently processing a block of data 
                                             or a key preparation (for  detion). */
/* Flags in the RISR register */
#define _FLAG_OUTRIS  0x01000002U  /*!< Output FIFO service raw interrupt status */
#define _FLAG_INRIS   0x01000001U  /*!< Input FIFO service raw interrupt status*/
#else /* */
/* status flags */
#define _FLAG_BUSY    _SR_BUSY   /*!< GCM process suspension forbidden */
#define _FLAG_WRERR   _SR_WRERR  /*!< Write Error                      */
#define _FLAG_RDERR   _SR_RDERR  /*!< Read error                       */
#define _FLAG_CCF     _SR_CCF    /*!< Computation completed            */
/* clearing flags */
#define _CCF_CLEAR    _CR_CCFC   /*!< Computation Complete Flag Clear */
#define _ERR_CLEAR    _CR_ERRC   /*!< Error Flag Clear  */
#endif /* End  or   */

/**
  * @}
  */

/** @defgroup _Configuration_Skip  Key and IV Configuration Skip Mode
  * @{
  */

#define _KEYIVCONFIG_ALWAYS        0x00000000U            /*!< Peripheral Key and IV configuration to do systematically */
#define _KEYIVCONFIG_ONCE          0x00000001U            /*!< Peripheral Key and IV configuration to do only once      */

/**
  * @}
  */


/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup _Exported_Macros  Exported Macros
  * @{
  */

/** @brief Reset  handle state
  * @param  __HANDLE__ specifies the  handle.
  * @retval None
  */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
#define __HAL__RESET_HANDLE_STATE(__HANDLE__) do{\
                                                      (__HANDLE__)->State = HAL__STATE_RESET;\
                                                      (__HANDLE__)->MspInitCallback = NULL;\
                                                      (__HANDLE__)->MspDeInitCallback = NULL;\
                                                     }while(0)
#else
#define __HAL__RESET_HANDLE_STATE(__HANDLE__) ( (__HANDLE__)->State = HAL__STATE_RESET)
#endif /* USE_HAL__REGISTER_CALLBACKS */

/**
  * @brief  Enable/Disable the  peripheral.
  * @param  __HANDLE__: specifies the  handle.
  * @retval None
  */
#if defined()
#define __HAL__ENABLE(__HANDLE__)  ((__HANDLE__)->Instance->CR |=  _CR_EN)
#define __HAL__DISABLE(__HANDLE__) ((__HANDLE__)->Instance->CR &=  ~_CR_EN)
#else /* */
#define __HAL__ENABLE(__HANDLE__)  ((__HANDLE__)->Instance->CR |=  _CR_EN)
#define __HAL__DISABLE(__HANDLE__) ((__HANDLE__)->Instance->CR &=  ~_CR_EN)
#endif /* End  or   */

/** @brief  Check whether the specified  status flag is set or not.
  * @param  __FLAG__: specifies the flag to check.
  *         This parameter can be one of the following values for Tiny:
  *            @arg @ref _FLAG_BUSY GCM process suspension forbidden
  *            @arg @ref _IT_WRERR Write Error
  *            @arg @ref _IT_RDERR Read Error
  *            @arg @ref _IT_CCF Computation Complete
  *         This parameter can be one of the following values for :
  *            @arg _FLAG_BUSY: The  core is currently processing a block of data
  *                                 or a key preparation (for  detion).
  *            @arg _FLAG_IFEM: Input FIFO is empty
  *            @arg _FLAG_IFNF: Input FIFO is not full
  *            @arg _FLAG_INRIS: Input FIFO service raw interrupt is pending
  *            @arg _FLAG_OFNE: Output FIFO is not empty
  *            @arg _FLAG_OFFU: Output FIFO is full
  *            @arg _FLAG_OUTRIS: Input FIFO service raw interrupt is pending
  * @retval The state of __FLAG__ (TRUE or FALSE).
  */
#define _FLAG_MASK  0x0000001FU
#if defined()
#define __HAL__GET_FLAG(__HANDLE__, __FLAG__) ((((uint8_t)((__FLAG__) >> 24)) == 0x01U)? \
                                                   ((((__HANDLE__)->Instance->RISR) & ((__FLAG__) \
                                                       & _FLAG_MASK)) == ((__FLAG__) & _FLAG_MASK)): \
                                                   ((((__HANDLE__)->Instance->RISR) & ((__FLAG__) & _FLAG_MASK))\
                                                    == ((__FLAG__) & _FLAG_MASK)))
#else /* */
#define __HAL__GET_FLAG(__HANDLE__, __FLAG__) (((__HANDLE__)->Instance->SR & (__FLAG__)) == (__FLAG__))
#endif /* End  or  */

/** @brief  Clear the  pending status flag.
  * @param  __FLAG__: specifies the flag to clear.
  *         This parameter can be one of the following values:
  *            @arg @ref _ERR_CLEAR Read (RDERR) or Write Error (WRERR) Flag Clear
  *            @arg @ref _CCF_CLEAR Computation Complete Flag (CCF) Clear
  * @param  __HANDLE__: specifies the  handle.
  * @retval None
  */

#if defined()
#define __HAL__CLEAR_FLAG(__HANDLE__, __FLAG__) SET_BIT((__HANDLE__)->Instance->CR, (__FLAG__))


/** @brief  Check whether the specified  interrupt source is enabled or not.
  * @param __INTERRUPT__:  interrupt source to check
  *         This parameter can be one of the following values for Tiny:
  *            @arg @ref _IT_ERRIE Error interrupt (used for RDERR and WRERR)
  *            @arg @ref _IT_CCFIE Computation Complete interrupt
  * @param  __HANDLE__: specifies the  handle.
  * @retval State of interruption (TRUE or FALSE).
  */

#define __HAL__GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR\
                                                              & (__INTERRUPT__)) == (__INTERRUPT__))

#endif /*  */

/** @brief  Check whether the specified  interrupt is set or not.
  * @param  __INTERRUPT__: specifies the interrupt to check.
  *         This parameter can be one of the following values for Tiny:
  *            @arg @ref _IT_WRERR Write Error
  *            @arg @ref _IT_RDERR Read Error
  *            @arg @ref _IT_CCF  Computation Complete
  *         This parameter can be one of the following values for :
  *            @arg _IT_INI: Input FIFO service masked interrupt status
  *            @arg _IT_OUTI: Output FIFO service masked interrupt status
  * @param  __HANDLE__: specifies the  handle.
  * @retval The state of __INTERRUPT__ (TRUE or FALSE).
  */
#if defined()
#define __HAL__GET_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->MISR\
                                                       & (__INTERRUPT__)) == (__INTERRUPT__))
#else /* */
#define __HAL__GET_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->SR & (__INTERRUPT__)) == (__INTERRUPT__))
#endif /* End  or  */

/**
  * @brief  Enable the  interrupt.
  * @param  __INTERRUPT__:  Interrupt.
  *         This parameter can be one of the following values for Tiny:
  *            @arg @ref _IT_ERRIE Error interrupt (used for RDERR and WRERR)
  *            @arg @ref _IT_CCFIE Computation Complete interrupt
  *         This parameter can be one of the following values for :
  *            @ _IT_INI : Input FIFO service interrupt mask.
  *            @ _IT_OUTI : Output FIFO service interrupt mask. interrupt.
  * @param  __HANDLE__: specifies the  handle.
  * @retval None
  */
#if defined()
#define __HAL__ENABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->IMSCR) |= (__INTERRUPT__))
#else /* */
#define __HAL__ENABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR) |= (__INTERRUPT__))
#endif /* End  or  */

/**
  * @brief  Disable the  interrupt.
  * @param  __INTERRUPT__:  Interrupt.
  *         This parameter can be one of the following values for Tiny:
  *            @arg @ref _IT_ERRIE Error interrupt (used for RDERR and WRERR)
  *            @arg @ref _IT_CCFIE Computation Complete interrupt
  *         This parameter can be one of the following values for :
  *            @ _IT_INI : Input FIFO service interrupt mask.
  *            @ _IT_OUTI : Output FIFO service interrupt mask. interrupt.
  * @param  __HANDLE__: specifies the  handle.
  * @retval None
  */
#if defined()
#define __HAL__DISABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->IMSCR) &= ~(__INTERRUPT__))
#else /* */
#define __HAL__DISABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->CR) &= ~(__INTERRUPT__))
#endif /* End  or  */

/**
  * @}
  */
#if defined (_CR_ALGOMODE__GCM)|| defined ()
/* Include  HAL Extended module */
#include "stm32f4xx_hal__ex.h"
#endif /*  or GCM CCM defined*/
/* Exported functions --------------------------------------------------------*/
/** @defgroup _Exported_Functions  Exported Functions
  * @{
  */

/** @addtogroup _Exported_Functions_Group1
  * @{
  */
HAL_StatusTypeDef HAL__Init(_HandleTypeDef *h);
HAL_StatusTypeDef HAL__DeInit(_HandleTypeDef *h);
void HAL__MspInit(_HandleTypeDef *h);
void HAL__MspDeInit(_HandleTypeDef *h);
HAL_StatusTypeDef HAL__SetConfig(_HandleTypeDef *h, _ConfigTypeDef *pConf);
HAL_StatusTypeDef HAL__GetConfig(_HandleTypeDef *h, _ConfigTypeDef *pConf);
#if (USE_HAL__REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL__RegisterCallback(_HandleTypeDef *h, HAL__CallbackIDTypeDef CallbackID,
                                            p_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL__UnRegisterCallback(_HandleTypeDef *h, HAL__CallbackIDTypeDef CallbackID);
#endif /* USE_HAL__REGISTER_CALLBACKS */
/**
  * @}
  */

/** @addtogroup _Exported_Functions_Group2
  * @{
  */

/* ention/detion ***********************************/
HAL_StatusTypeDef HAL__Ent(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output,
                                   uint32_t Timeout);
HAL_StatusTypeDef HAL__Det(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output,
                                   uint32_t Timeout);
HAL_StatusTypeDef HAL__Ent_IT(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output);
HAL_StatusTypeDef HAL__Det_IT(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output);
HAL_StatusTypeDef HAL__Ent_DMA(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output);
HAL_StatusTypeDef HAL__Det_DMA(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output);

/**
  * @}
  */


/** @addtogroup _Exported_Functions_Group3
  * @{
  */
/* Interrupt Handler functions  **********************************************/
void HAL__IRQHandler(_HandleTypeDef *h);
HAL__STATETypeDef HAL__GetState(_HandleTypeDef *h);
void HAL__InCpltCallback(_HandleTypeDef *h);
void HAL__OutCpltCallback(_HandleTypeDef *h);
void HAL__ErrorCallback(_HandleTypeDef *h);
uint32_t HAL__GetError(_HandleTypeDef *h);

/**
  * @}
  */

/**
  * @}
  */

/* Private macros --------------------------------------------------------*/
/** @defgroup _Private_Macros    Private Macros
  * @{
  */

/** @defgroup _IS__Definitions  Private macros to check input parameters
  * @{
  */
#if defined()
#if defined (_CR_ALGOMODE__GCM)
#define IS__ALGORITHM(ALGORITHM) (((ALGORITHM) == _DES_ECB)   || \
                                      ((ALGORITHM)  == _DES_CBC)   || \
                                      ((ALGORITHM)  == _TDES_ECB)  || \
                                      ((ALGORITHM)  == _TDES_CBC)  || \
                                      ((ALGORITHM)  == __ECB)   || \
                                      ((ALGORITHM)  == __CBC)   || \
                                      ((ALGORITHM)  == __CTR)   || \
                                      ((ALGORITHM)  == __GCM)   || \
                                      ((ALGORITHM)  == __CCM))
#else /*NO GCM CCM */
#define IS__ALGORITHM(ALGORITHM) (((ALGORITHM) == _DES_ECB)   || \
                                      ((ALGORITHM)  == _DES_CBC)   || \
                                      ((ALGORITHM)  == _TDES_ECB)  || \
                                      ((ALGORITHM)  == _TDES_CBC)  || \
                                      ((ALGORITHM)  == __ECB)   || \
                                      ((ALGORITHM)  == __CBC)   || \
                                      ((ALGORITHM)  == __CTR))
#endif /* GCM CCM defined*/
#define IS__KEYSIZE(KEYSIZE)(((KEYSIZE) == _KEYSIZE_128B)   || \
                                 ((KEYSIZE) == _KEYSIZE_192B)   || \
                                 ((KEYSIZE) == _KEYSIZE_256B))
#else /* */
#define IS__ALGORITHM(ALGORITHM) (((ALGORITHM) == __ECB)   || \
                                      ((ALGORITHM)  == __CBC)   || \
                                      ((ALGORITHM)  == __CTR)  || \
                                      ((ALGORITHM)  == __GCM_GMAC)|| \
                                      ((ALGORITHM)  == __CCM))


#define IS__KEYSIZE(KEYSIZE)(((KEYSIZE) == _KEYSIZE_128B)   || \
                                 ((KEYSIZE) == _KEYSIZE_256B))
#endif /* End  or  */

#define IS__DATATYPE(DATATYPE)(((DATATYPE) == _DATATYPE_32B)   || \
                                   ((DATATYPE) == _DATATYPE_16B) || \
                                   ((DATATYPE) == _DATATYPE_8B) || \
                                   ((DATATYPE) == _DATATYPE_1B))

#define IS__INIT(CONFIG)(((CONFIG) == _KEYIVCONFIG_ALWAYS) || \
                             ((CONFIG) == _KEYIVCONFIG_ONCE))
/**
  * @}
  */

/**
  * @}
  */


/* Private constants ---------------------------------------------------------*/
/** @defgroup _Private_Constants  Private Constants
  * @{
  */

/**
  * @}
  */
/* Private defines -----------------------------------------------------------*/
/** @defgroup _Private_Defines  Private Defines
  * @{
  */

/**
  * @}
  */

/* Private variables ---------------------------------------------------------*/
/** @defgroup _Private_Variables  Private Variables
  * @{
  */

/**
  * @}
  */
/* Private functions prototypes ----------------------------------------------*/
/** @defgroup _Private_Functions_Prototypes  Private Functions Prototypes
  * @{
  */

/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @defgroup _Private_Functions  Private Functions
  * @{
  */

/**
  * @}
  */


/**
  * @}
  */


/**
  * @}
  */
#endif /* Tiny or */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_HAL__H */

