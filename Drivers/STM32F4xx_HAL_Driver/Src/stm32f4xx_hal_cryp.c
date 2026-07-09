/**
  ******************************************************************************
  * @file    stm32f4xx_hal_.c
  * @author  MCD Application Team
  * @brief    HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the tography () peripheral:
  *           + Initialization, de-initialization, set config and get config  functions
  *           + DES/TDES,  processing functions
  *           + DMA callback functions
  *           +  IRQ handler management
  *           + Peripheral State functions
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
      The  HAL driver can be used in  or Tiny IP as follows:

      (#)Initialize the  low level resources by implementing the HAL__MspInit():
         (##) Enable the  interface clock using __HAL_RCC__CLK_ENABLE()or
              __HAL_RCC__CLK_ENABLE for Tiny IP
         (##) In case of using interrupts (e.g. HAL__Ent_IT())
             (+++) Configure the  interrupt priority using HAL_NVIC_SetPriority()
             (+++) Enable the  IRQ handler using HAL_NVIC_EnableIRQ()
             (+++) In  IRQ handler, call HAL__IRQHandler()
         (##) In case of using DMA to control data transfer (e.g. HAL__Ent_DMA())
             (+++) Enable the DMAx interface clock using __RCC_DMAx_CLK_ENABLE()
             (+++) Configure and enable two DMA streams one for managing data transfer from
                 memory to peripheral (input stream) and another stream for managing data
                 transfer from peripheral to memory (output stream)
             (+++) Associate the initialized DMA handle to the  DMA handle
                 using  __HAL_LINKDMA()
             (+++) Configure the priority and enable the NVIC for the transfer complete
                 interrupt on the two DMA Streams. The output stream should have higher
                 priority than the input stream HAL_NVIC_SetPriority() and HAL_NVIC_EnableIRQ()

      (#)Initialize the  according to the specified parameters :
         (##) The data type: 1-bit, 8-bit, 16-bit or 32-bit.
         (##) The key size: 128, 192 or 256.
         (##) The AlgoMode DES/ TDES Algorithm ECB/CBC or  Algorithm ECB/CBC/CTR/GCM or CCM.
         (##) The initialization vector (counter). It is not used in ECB mode.
         (##) The key buffer used for ention/detion.
         (##) The Header used only in  GCM and CCM Algorithm for authentication.
         (##) The HeaderSize The size of header buffer in word.
         (##) The B0 block is the first authentication block used only  in  CCM mode.

      (#)Three processing (ention/detion) functions are available:
         (##) Polling mode: ention and detion APIs are blocking functions
              i.e. they process the data and wait till the processing is finished,
              e.g. HAL__Ent & HAL__Det
         (##) Interrupt mode: ention and detion APIs are not blocking functions
              i.e. they process the data under interrupt,
              e.g. HAL__Ent_IT & HAL__Det_IT
         (##) DMA mode: ention and detion APIs are not blocking functions
              i.e. the data transfer is ensured by DMA,
              e.g. HAL__Ent_DMA & HAL__Det_DMA

      (#)When the processing function is called at first time after HAL__Init()
         the  peripheral is configured and processes the buffer in input.
         At second call, no need to Initialize the , user have to get current configuration via
         HAL__GetConfig() API, then only  HAL__SetConfig() is requested to set
         new parameters, finally user can  start ention/detion.

       (#)Call HAL__DeInit() to deinitialize the  peripheral.

       (#)To process a single message with consecutive calls to HAL__Ent() or HAL__Det()
          without having to configure again the Key or the Initialization Vector between each API call,
          the field KeyIVConfigSkip of the initialization structure must be set to _KEYIVCONFIG_ONCE.
          Same is true for consecutive calls of HAL__Ent_IT(), HAL__Det_IT(), HAL__Ent_DMA()
          or HAL__Det_DMA().

    [..]
      The tographic processor supports following standards:
      (#) The data ention standard (DES) and Triple-DES (TDES) supported only by 1 IP:
         (##)64-bit data block processing
         (##) chaining modes supported :
             (+++)  Electronic Code Book(ECB)
             (+++)  Cipher Block Chaining (CBC)
         (##) keys length supported :64-bit, 128-bit and 192-bit.
      (#) The advanced ention standard () supported  by 1 & Tiny IP:
         (##)128-bit data block processing
         (##) chaining modes supported :
             (+++)  Electronic Code Book(ECB)
             (+++)  Cipher Block Chaining (CBC)
             (+++)  Counter mode (CTR)
             (+++)  Galois/counter mode (GCM/GMAC)
             (+++)  Counter with Cipher Block Chaining-Message(CCM)
         (##) keys length Supported :
             (+++) for 1 IP: 128-bit, 192-bit and 256-bit.
             (+++) for Tiny IP:  128-bit and 256-bit

    [..]  This section describes the  Galois/counter mode (GCM) supported by both 1 IP:
      (#)  Algorithm supported :
         (##) Galois/counter mode (GCM)
         (##) Galois message authentication code (GMAC) :is exactly the same as
              GCM algorithm composed only by an header.
      (#)  Four phases are performed in GCM :
         (##) Init phase: IP prepares the GCM hash subkey (H) and do the IV processing
         (##) Header phase: IP processes the Additional Authenticated Data (AAD), with hash
          computation only.
         (##) Payload phase: IP processes the plaintext (P) with hash computation + keystream
          ention + data XORing. It works in a similar way for ciphertext (C).
         (##) Final phase: IP generates the authenticated tag (T) using the last block of data.
      (#)  structure of message construction in GCM is defined as below  :
         (##) 16 bytes Initial Counter Block (ICB)composed of IV and counter
         (##) The authenticated header A (also knows as Additional Authentication Data AAD)
          this part of the message is only authenticated, not ented.
         (##) The plaintext message P is both authenticated and ented as ciphertext.
          GCM standard specifies that ciphertext has same bit length as the plaintext.
         (##) The last block is composed of the length of A (on 64 bits) and the length of ciphertext
          (on 64 bits)

    [..]  This section describe The  Counter with Cipher Block Chaining-Message
          Authentication Code (CCM) supported by both 1 IP:
      (#)  Specific parameters for CCM  :

         (##) B0 block  : According to NIST Special Publication 800-38C,
            The first block B0 is formatted as follows, where l(m) is encoded in
            most-significant-byte first order(see below table 3)

              (+++)  Q: a bit string representation of the octet length of P (plaintext)
              (+++)  q The octet length of the binary representation of the octet length of the payload
              (+++)  A nonce (N), n The octet length of the where n+q=15.
              (+++)  Flags: most significant octet containing four flags for control information,
              (+++)  t The octet length of the MAC.
         (##) B1 block (header) : associated data length(a) concatenated with Associated Data (A)
              the associated data length expressed in bytes (a) defined as below:
            (+++)  If 0 < a < 216-28, then it is encoded as [a]16, i.e. two octets
            (+++)  If 216-28 < a < 232, then it is encoded as 0xff || 0xfe || [a]32, i.e. six octets
            (+++)  If 232 < a < 264, then it is encoded as 0xff || 0xff || [a]64, i.e. ten octets
         (##) CTRx block  : control blocks
            (+++) Generation of CTR1 from first block B0 information :
              equal to B0 with first 5 bits zeroed and most significant bits storing octet
              length of P also zeroed, then incremented by one ( see below Table 4)
            (+++) Generation of CTR0: same as CTR1 with bit[0] set to zero.

      (#)  Four phases are performed in CCM for 1 IP:
         (##) Init phase: IP prepares the GCM hash subkey (H) and do the IV processing
         (##) Header phase: IP processes the Additional Authenticated Data (AAD), with hash
          computation only.
         (##) Payload phase: IP processes the plaintext (P) with hash computation + keystream
          ention + data XORing. It works in a similar way for ciphertext (C).
         (##) Final phase: IP generates the authenticated tag (T) using the last block of data.

  *** Callback registration ***
  =============================================

  The compilation define  USE_HAL__REGISTER_CALLBACKS when set to 1
  allows the user to configure dynamically the driver callbacks.
  Use Functions HAL__RegisterCallback() or HAL__RegisterXXXCallback()
  to register an interrupt callback.

  Function HAL__RegisterCallback() allows to register following callbacks:
    (+) InCpltCallback     :  Input FIFO transfer completed callback.
    (+) OutCpltCallback    : Output FIFO transfer completed callback.
    (+) ErrorCallback      : callback for error detection.
    (+) MspInitCallback    :  MspInit.
    (+) MspDeInitCallback  :  MspDeInit.
  This function takes as parameters the HAL peripheral handle, the Callback ID
  and a pointer to the user callback function.

  Use function HAL__UnRegisterCallback() to reset a callback to the default
  weak function.
  HAL__UnRegisterCallback() takes as parameters the HAL peripheral handle,
  and the Callback ID.
  This function allows to reset following callbacks:
    (+) InCpltCallback     :  Input FIFO transfer completed callback.
    (+) OutCpltCallback    : Output FIFO transfer completed callback.
    (+) ErrorCallback      : callback for error detection.
    (+) MspInitCallback    :  MspInit.
    (+) MspDeInitCallback  :  MspDeInit.

  By default, after the HAL__Init() and when the state is HAL__STATE_RESET
  all callbacks are set to the corresponding weak functions :
  examples HAL__InCpltCallback() , HAL__OutCpltCallback().
  Exception done for MspInit and MspDeInit functions that are
  reset to the legacy weak function in the HAL__Init()/ HAL__DeInit() only when
  these callbacks are null (not registered beforehand).
  if not, MspInit or MspDeInit are not null, the HAL__Init() / HAL__DeInit()
  keep and use the user MspInit/MspDeInit functions (registered beforehand)

  Callbacks can be registered/unregistered in HAL__STATE_READY state only.
  Exception done MspInit/MspDeInit callbacks that can be registered/unregistered
  in HAL__STATE_READY or HAL__STATE_RESET state,
  thus registered (user) MspInit/DeInit callbacks can be used during the Init/DeInit.
  In that case first register the MspInit/MspDeInit user callbacks
  using HAL__RegisterCallback() before calling HAL__DeInit()
  or HAL__Init() function.

  When The compilation define USE_HAL__REGISTER_CALLBACKS is set to 0 or
  not defined, the callback registration feature is not available and all callbacks
  are set to the corresponding weak functions.

  Table 1. Initial Counter Block (ICB)
          +-------------------------------------------------------+
          |       Initialization vector (IV)      |  Counter      |
          |----------------|----------------|-----------|---------|
         127              95                63            31       0


              Bit Number    Register           Contents
              ----------   ---------------       -----------
              127 ...96    _IV1R[31:0]     ICB[127:96]
              95  ...64    _IV1L[31:0]     B0[95:64]
              63 ... 32    _IV0R[31:0]     ICB[63:32]
              31 ... 0     _IV0L[31:0]     ICB[31:0], where 32-bit counter= 0x2

  Table 2.  GCM last block definition

          +-------------------------------------------------------------------+
          |  Bit[0]   |  Bit[32]           |  Bit[64]  | Bit[96]              |
          |-----------|--------------------|-----------|----------------------|
          |   0x0     | Header length[31:0]|     0x0   | Payload length[31:0] |
          |-----------|--------------------|-----------|----------------------|

  Table 3. B0 block
                Octet Number   Contents
                ------------   ---------
                0              Flags
                1 ... 15-q     Nonce N
                16-q ... 15    Q

            the Flags field is formatted as follows:

                Bit Number   Contents
                ----------   ----------------------
                7            Reserved (always zero)
                6            Adata
                5 ... 3      (t-2)/2
                2 ... 0      [q-1]3

 Table 4. CTRx block
                Bit Number    Register           Contents
                ----------   ---------------       -----------
                127 ...96    _IV1R[31:0]     B0[127:96], where Q length bits are set to 0, except for
                                                 bit 0 that is set to 1
                95  ...64    _IV1L[31:0]     B0[95:64]
                63 ... 32    _IV0R[31:0]     B0[63:32]
                31 ... 0     _IV0L[31:0]     B0[31:0], where flag bits set to 0

  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

#if defined ()  || defined ()

/** @defgroup  
  * @brief  HAL module driver.
  * @{
  */


#ifdef HAL__MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @addtogroup _Private_Defines
  * @{
  */
#define _TIMEOUT_KEYPREPARATION      82U         /*The latency of key preparation operation is 82 clock cycles.*/
#define _TIMEOUT_GCMCCMINITPHASE     299U        /*  The latency of  GCM/CCM init phase to prepare hash subkey is
                                                         299 clock cycles.*/
#define _TIMEOUT_GCMCCMHEADERPHASE   290U        /*  The latency of  GCM/CCM header phase is 290 clock cycles.*/

#define  _PHASE_READY                0x00000001U /*!<  peripheral is ready for initialization. */
#define  _PHASE_PROCESS              0x00000002U /*!<  peripheral is in processing phase */

#if defined()
#define _OPERATINGMODE_ENT                   0x00000000U     /*!< Ention mode(Mode 1)  */
#define _OPERATINGMODE_KEYDERIVATION             _CR_MODE_0   /*!< Key derivation mode  only used when performing ECB and CBC detions (Mode 2) */
#define _OPERATINGMODE_DET                   _CR_MODE_1   /*!< Detion    (Mode 3)    */
#define _OPERATINGMODE_KEYDERIVATION_DET     _CR_MODE     /*!< Key derivation and detion only used when performing ECB and CBC detions (Mode 4) */
#define _PHASE_INIT                              0x00000000U        /*!< GCM/GMAC (or CCM) init phase */
#define _PHASE_HEADER                            _CR_GCMPH_0     /*!< GCM/GMAC or CCM header phase */
#define _PHASE_PAYLOAD                           _CR_GCMPH_1     /*!< GCM(/CCM) payload phase      */
#define _PHASE_FINAL                             _CR_GCMPH       /*!< GCM/GMAC or CCM  final phase */
#else  /*  */
#define _PHASE_INIT                              0x00000000U             /*!< GCM/GMAC (or CCM) init phase */
#define _PHASE_HEADER                            _CR_GCM_CCMPH_0     /*!< GCM/GMAC or CCM header phase */
#define _PHASE_PAYLOAD                           _CR_GCM_CCMPH_1     /*!< GCM(/CCM) payload phase      */
#define _PHASE_FINAL                             _CR_GCM_CCMPH       /*!< GCM/GMAC or CCM  final phase */
#define _OPERATINGMODE_ENT                   0x00000000U             /*!< Ention mode   */
#define _OPERATINGMODE_DET                   _CR_ALGODIR         /*!< Detion        */
#endif /* End  or   */

/*  CTR1 information to use in CCM algorithm */
#define _CCM_CTR1_0                  0x07FFFFFFU
#define _CCM_CTR1_1                  0xFFFFFF00U
#define _CCM_CTR1_2                  0x00000001U


/**
  * @}
  */


/* Private macro -------------------------------------------------------------*/
/** @addtogroup _Private_Macros
  * @{
  */

#if defined()

#define _SET_PHASE(__HANDLE__, __PHASE__)  do{(__HANDLE__)->Instance->CR &= (uint32_t)(~_CR_GCM_CCMPH);\
                                                        (__HANDLE__)->Instance->CR |= (uint32_t)(__PHASE__);\
                                                       }while(0)

#define HAL__FIFO_FLUSH(__HANDLE__) ((__HANDLE__)->Instance->CR |=  _CR_FFLUSH)

#else /**/
#define _SET_PHASE(__HANDLE__, __PHASE__)  do{(__HANDLE__)->Instance->CR &= (uint32_t)(~_CR_GCMPH);\
                                                        (__HANDLE__)->Instance->CR |= (uint32_t)(__PHASE__);\
                                                       }while(0)
#endif /* End  or */


/**
  * @}
  */

/* Private struct -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/** @addtogroup _Private_Functions_prototypes
  * @{
  */

static void _SetDMAConfig(_HandleTypeDef *h, uint32_t inputaddr, uint16_t Size, uint32_t outputaddr);
static void _DMAInCplt(DMA_HandleTypeDef *hdma);
static void _DMAOutCplt(DMA_HandleTypeDef *hdma);
static void _DMAError(DMA_HandleTypeDef *hdma);
static void _SetKey(_HandleTypeDef *h, uint32_t KeySize);
static void __IT(_HandleTypeDef *h);
#if defined (_CR_ALGOMODE__GCM)|| defined ()
static HAL_StatusTypeDef _GCMCCM_SetHeaderPhase(_HandleTypeDef *h, uint32_t Timeout);
static void _GCMCCM_SetPayloadPhase_IT(_HandleTypeDef *h);
static void _GCMCCM_SetHeaderPhase_IT(_HandleTypeDef *h);
static HAL_StatusTypeDef _GCMCCM_SetHeaderPhase_DMA(_HandleTypeDef *h);
static void _Workaround(_HandleTypeDef *h, uint32_t Timeout);
static HAL_StatusTypeDef _GCM_Process_DMA(_HandleTypeDef *h);
static HAL_StatusTypeDef _GCM_Process_IT(_HandleTypeDef *h);
static HAL_StatusTypeDef _GCM_Process(_HandleTypeDef *h, uint32_t Timeout);
static HAL_StatusTypeDef _CCM_Process(_HandleTypeDef *h, uint32_t Timeout);
static HAL_StatusTypeDef _CCM_Process_IT(_HandleTypeDef *h);
static HAL_StatusTypeDef _CCM_Process_DMA(_HandleTypeDef *h);
#endif /*  or GCM CCM defined*/
static void __ProcessData(_HandleTypeDef *ht, uint32_t Timeout);
static HAL_StatusTypeDef __Ent(_HandleTypeDef *h, uint32_t Timeout);
static HAL_StatusTypeDef __Det(_HandleTypeDef *h, uint32_t Timeout);
static HAL_StatusTypeDef __Det_IT(_HandleTypeDef *h);
static HAL_StatusTypeDef __Ent_IT(_HandleTypeDef *h);
static HAL_StatusTypeDef __Det_DMA(_HandleTypeDef *h);
#if defined ()
static void _TDES_IT(_HandleTypeDef *h);
#if defined (_CR_ALGOMODE__GCM)
static HAL_StatusTypeDef _WaitOnIFEMFlag(_HandleTypeDef *h, uint32_t Timeout);
#endif /* GCM CCM defined*/
static HAL_StatusTypeDef _WaitOnBUSYFlag(_HandleTypeDef *h, uint32_t Timeout);
static HAL_StatusTypeDef _WaitOnOFNEFlag(_HandleTypeDef *h, uint32_t Timeout);
static HAL_StatusTypeDef _TDES_Process(_HandleTypeDef *h, uint32_t Timeout);
#else /**/
static HAL_StatusTypeDef _WaitOnCCFlag(_HandleTypeDef *h, uint32_t Timeout);
#endif /* End  or  */

/**
  * @}
  */

/* Exported functions ---------------------------------------------------------*/

/** @defgroup _Exported_Functions  Exported Functions
  * @{
  */


/** @defgroup _Exported_Functions_Group1 Initialization and de-initialization functions
  *  @brief    Initialization and Configuration functions.
  *
@verbatim
  ========================================================================================
     ##### Initialization, de-initialization and Set and Get configuration functions #####
  ========================================================================================
    [..]  This section provides functions allowing to:
      (+) Initialize the 
      (+) DeInitialize the 
      (+) Initialize the  MSP
      (+) DeInitialize the  MSP
      (+) configure  (HAL__SetConfig) with the specified parameters in the _ConfigTypeDef
          Parameters which are configured in This section are :
          (+) Key size
          (+) Data Type : 32,16, 8 or 1bit
          (+) AlgoMode :
              - for 1 IP :
                 ECB and CBC in DES/TDES Standard
                 ECB,CBC,CTR,GCM/GMAC and CCM in  Standard.
              - for Tiny2 IP, only ECB,CBC,CTR,GCM/GMAC and CCM in  Standard are supported.
      (+) Get  configuration (HAL__GetConfig) from the specified parameters in the _HandleTypeDef


@endverbatim
  * @{
  */


/**
  * @brief  Initializes the  according to the specified
  *         parameters in the _ConfigTypeDef and creates the associated handle.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__Init(_HandleTypeDef *h)
{
  /* Check the  handle allocation */
  if (h == NULL)
  {
    return HAL_ERROR;
  }

  /* Check parameters */
  assert_param(IS__KEYSIZE(h->Init.KeySize));
  assert_param(IS__DATATYPE(h->Init.DataType));
  assert_param(IS__ALGORITHM(h->Init.Algorithm));
  assert_param(IS__INIT(h->Init.KeyIVConfigSkip));

#if (USE_HAL__REGISTER_CALLBACKS == 1)
  if (h->State == HAL__STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    h->Lock = HAL_UNLOCKED;

    h->InCpltCallback  = HAL__InCpltCallback;  /* Legacy weak InCpltCallback   */
    h->OutCpltCallback = HAL__OutCpltCallback; /* Legacy weak OutCpltCallback  */
    h->ErrorCallback   = HAL__ErrorCallback;   /* Legacy weak ErrorCallback    */

    if (h->MspInitCallback == NULL)
    {
      h->MspInitCallback = HAL__MspInit; /* Legacy weak MspInit  */
    }

    /* Init the low level hardware */
    h->MspInitCallback(h);
  }
#else
  if (h->State == HAL__STATE_RESET)
  {
    /* Allocate lock resource and initialize it */
    h->Lock = HAL_UNLOCKED;

    /* Init the low level hardware */
    HAL__MspInit(h);
  }
#endif /* (USE_HAL__REGISTER_CALLBACKS) */

  /* Set the key size(This bit field is don't care in the DES or TDES modes) data type and Algorithm */
#if defined ()

  MODIFY_REG(h->Instance->CR, _CR_DATATYPE | _CR_KEYSIZE | _CR_ALGOMODE,
             h->Init.DataType | h->Init.KeySize | h->Init.Algorithm);

#else /**/

  MODIFY_REG(h->Instance->CR, _CR_DATATYPE | _CR_KEYSIZE | _CR_CHMOD,
             h->Init.DataType | h->Init.KeySize | h->Init.Algorithm);

#endif  /* End  or */

  /* Reset Error Code field */
  h->ErrorCode = HAL__ERROR_NONE;

  /* Change the  state */
  h->State = HAL__STATE_READY;

  /* Set the default  phase */
  h->Phase = _PHASE_READY;

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  De-Initializes the  peripheral.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__DeInit(_HandleTypeDef *h)
{
  /* Check the  handle allocation */
  if (h == NULL)
  {
    return HAL_ERROR;
  }

  /* Set the default  phase */
  h->Phase = _PHASE_READY;

  /* Reset InCount and OutCount */
  h->InCount = 0;
  h->OutCount = 0;
  h->HeaderCount = 0;

  /* Disable the  peripheral clock */
  __HAL__DISABLE(h);

#if (USE_HAL__REGISTER_CALLBACKS == 1)

  if (h->MspDeInitCallback == NULL)
  {
    h->MspDeInitCallback = HAL__MspDeInit; /* Legacy weak MspDeInit  */
  }
  /* DeInit the low level hardware */
  h->MspDeInitCallback(h);

#else

  /* DeInit the low level hardware: CLOCK, NVIC.*/
  HAL__MspDeInit(h);

#endif /* USE_HAL__REGISTER_CALLBACKS */

  /* Change the  state */
  h->State = HAL__STATE_RESET;

  /* Release Lock */
  __HAL_UNLOCK(h);

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Configure the  according to the specified
  *         parameters in the _ConfigTypeDef
  * @param  h: pointer to a _HandleTypeDef structure
  * @param  pConf: pointer to a _ConfigTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__SetConfig(_HandleTypeDef *h, _ConfigTypeDef *pConf)
{
  /* Check the  handle allocation */
  if ((h == NULL) || (pConf == NULL))
  {
    return HAL_ERROR;
  }

  /* Check parameters */
  assert_param(IS__KEYSIZE(pConf->KeySize));
  assert_param(IS__DATATYPE(pConf->DataType));
  assert_param(IS__ALGORITHM(pConf->Algorithm));

  if (h->State == HAL__STATE_READY)
  {
    /* Change the  state */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /* Set   parameters  */
    h->Init.DataType   = pConf->DataType;
    h->Init.pKey       = pConf->pKey;
    h->Init.Algorithm  = pConf->Algorithm;
    h->Init.KeySize    = pConf->KeySize;
    h->Init.pInitVect  = pConf->pInitVect;
    h->Init.Header     = pConf->Header;
    h->Init.HeaderSize = pConf->HeaderSize;
    h->Init.B0         = pConf->B0;
    h->Init.DataWidthUnit = pConf->DataWidthUnit;
    h->Init.KeyIVConfigSkip = pConf->KeyIVConfigSkip;
    h->Init.HeaderWidthUnit = pConf->HeaderWidthUnit;

    /* Set the key size(This bit field is don't care in the DES or TDES modes) data type, AlgoMode and operating mode*/
#if defined ()

    MODIFY_REG(h->Instance->CR, _CR_DATATYPE | _CR_KEYSIZE | _CR_ALGOMODE,
               h->Init.DataType | h->Init.KeySize | h->Init.Algorithm);

#else /**/
    MODIFY_REG(h->Instance->CR, _CR_DATATYPE | _CR_KEYSIZE | _CR_CHMOD,
               h->Init.DataType | h->Init.KeySize | h->Init.Algorithm);

    /*clear error flags*/
    __HAL__CLEAR_FLAG(h, _ERR_CLEAR);

#endif  /* End  or  */

    /* Process Unlocked */
    __HAL_UNLOCK(h);

    /* Reset Error Code field */
    h->ErrorCode = HAL__ERROR_NONE;

    /* Change the  state */
    h->State = HAL__STATE_READY;

    /* Set the default  phase */
    h->Phase = _PHASE_READY;

    /* Return function status */
    return HAL_OK;
  }
  else
  {
    /* Process Unlocked */
    __HAL_UNLOCK(h);

    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
    return HAL_ERROR;
  }
}

/**
  * @brief  Get  Configuration parameters in associated handle.
  * @param  pConf: pointer to a _ConfigTypeDef structure
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__GetConfig(_HandleTypeDef *h, _ConfigTypeDef *pConf)
{
  /* Check the  handle allocation */
  if ((h == NULL) || (pConf == NULL))
  {
    return HAL_ERROR;
  }

  if (h->State == HAL__STATE_READY)
  {
    /* Change the  state */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /* Get   parameters  */
    pConf->DataType        = h->Init.DataType;
    pConf->pKey            = h->Init.pKey;
    pConf->Algorithm       = h->Init.Algorithm;
    pConf->KeySize         = h->Init.KeySize ;
    pConf->pInitVect       = h->Init.pInitVect;
    pConf->Header          = h->Init.Header ;
    pConf->HeaderSize      = h->Init.HeaderSize;
    pConf->B0              = h->Init.B0;
    pConf->DataWidthUnit   = h->Init.DataWidthUnit;
    pConf->KeyIVConfigSkip = h->Init.KeyIVConfigSkip;
    pConf->HeaderWidthUnit = h->Init.HeaderWidthUnit;

    /* Process Unlocked */
    __HAL_UNLOCK(h);

    /* Change the  state */
    h->State = HAL__STATE_READY;

    /* Return function status */
    return HAL_OK;
  }
  else
  {
    /* Process Unlocked */
    __HAL_UNLOCK(h);

    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
    return HAL_ERROR;
  }
}
/**
  * @brief  Initializes the  MSP.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval None
  */
__weak void HAL__MspInit(_HandleTypeDef *h)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(h);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL__MspInit can be implemented in the user file
   */
}

/**
  * @brief  DeInitializes  MSP.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval None
  */
__weak void HAL__MspDeInit(_HandleTypeDef *h)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(h);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL__MspDeInit can be implemented in the user file
   */
}

#if (USE_HAL__REGISTER_CALLBACKS == 1)
/**
  * @brief  Register a User  Callback
  *         To be used instead of the weak predefined callback
  * @param h  handle
  * @param CallbackID ID of the callback to be registered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL__INPUT_COMPLETE_CB_ID Input FIFO transfer completed callback ID
  *          @arg @ref HAL__OUTPUT_COMPLETE_CB_ID Output FIFO transfer completed callback ID
  *          @arg @ref HAL__ERROR_CB_ID Error callback ID
  *          @arg @ref HAL__MSPINIT_CB_ID MspInit callback ID
  *          @arg @ref HAL__MSPDEINIT_CB_ID MspDeInit callback ID
  * @param pCallback pointer to the Callback function
  * @retval status
  */
HAL_StatusTypeDef HAL__RegisterCallback(_HandleTypeDef *h, HAL__CallbackIDTypeDef CallbackID,
                                            p_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (pCallback == NULL)
  {
    /* Update the error code */
    h->ErrorCode |= HAL__ERROR_INVALID_CALLBACK;

    return HAL_ERROR;
  }
  /* Process locked */
  __HAL_LOCK(h);

  if (h->State == HAL__STATE_READY)
  {
    switch (CallbackID)
    {
      case HAL__INPUT_COMPLETE_CB_ID :
        h->InCpltCallback = pCallback;
        break;

      case HAL__OUTPUT_COMPLETE_CB_ID :
        h->OutCpltCallback = pCallback;
        break;

      case HAL__ERROR_CB_ID :
        h->ErrorCallback = pCallback;
        break;

      case HAL__MSPINIT_CB_ID :
        h->MspInitCallback = pCallback;
        break;

      case HAL__MSPDEINIT_CB_ID :
        h->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        h->ErrorCode |= HAL__ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (h->State == HAL__STATE_RESET)
  {
    switch (CallbackID)
    {
      case HAL__MSPINIT_CB_ID :
        h->MspInitCallback = pCallback;
        break;

      case HAL__MSPDEINIT_CB_ID :
        h->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        h->ErrorCode |= HAL__ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    h->ErrorCode |= HAL__ERROR_INVALID_CALLBACK;
    /* Return error status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(h);

  return status;
}

/**
  * @brief  Unregister an  Callback
  *          callback is redirected to the weak predefined callback
  * @param h  handle
  * @param CallbackID ID of the callback to be unregistered
  *        This parameter can be one of the following values:
  *          @arg @ref HAL__INPUT_COMPLETE_CB_ID Input FIFO transfer completed callback ID
  *          @arg @ref HAL__OUTPUT_COMPLETE_CB_ID Output FIFO transfer completed callback ID
  *          @arg @ref HAL__ERROR_CB_ID Error callback ID
  *          @arg @ref HAL__MSPINIT_CB_ID MspInit callback ID
  *          @arg @ref HAL__MSPDEINIT_CB_ID MspDeInit callback ID
  * @retval status
  */
HAL_StatusTypeDef HAL__UnRegisterCallback(_HandleTypeDef *h, HAL__CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Process locked */
  __HAL_LOCK(h);

  if (h->State == HAL__STATE_READY)
  {
    switch (CallbackID)
    {
      case HAL__INPUT_COMPLETE_CB_ID :
        h->InCpltCallback = HAL__InCpltCallback;  /* Legacy weak  InCpltCallback  */
        break;

      case HAL__OUTPUT_COMPLETE_CB_ID :
        h->OutCpltCallback = HAL__OutCpltCallback;         /* Legacy weak OutCpltCallback       */
        break;

      case HAL__ERROR_CB_ID :
        h->ErrorCallback = HAL__ErrorCallback;           /* Legacy weak ErrorCallback        */
        break;

      case HAL__MSPINIT_CB_ID :
        h->MspInitCallback = HAL__MspInit;
        break;

      case HAL__MSPDEINIT_CB_ID :
        h->MspDeInitCallback = HAL__MspDeInit;
        break;

      default :
        /* Update the error code */
        h->ErrorCode |= HAL__ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (h->State == HAL__STATE_RESET)
  {
    switch (CallbackID)
    {
      case HAL__MSPINIT_CB_ID :
        h->MspInitCallback = HAL__MspInit;
        break;

      case HAL__MSPDEINIT_CB_ID :
        h->MspDeInitCallback = HAL__MspDeInit;
        break;

      default :
        /* Update the error code */
        h->ErrorCode |= HAL__ERROR_INVALID_CALLBACK;
        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    h->ErrorCode |= HAL__ERROR_INVALID_CALLBACK;
    /* Return error status */
    status =  HAL_ERROR;
  }

  /* Release Lock */
  __HAL_UNLOCK(h);

  return status;
}
#endif /* USE_HAL_UART_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @defgroup _Exported_Functions_Group2  Ent Det functions
  *  @brief   processing functions.
  *
@verbatim
  ==============================================================================
                      ##### Ent Det  functions #####
  ==============================================================================
    [..]  This section provides API allowing to Ent/Det Data following
          Standard DES/TDES or , and Algorithm configured by the user:
      (+) Standard DES/TDES only supported by 1 IP, below list of Algorithm supported :
           - Electronic Code Book(ECB)
           - Cipher Block Chaining (CBC)
      (+) Standard   supported by 1 IP & Tiny, list of Algorithm supported:
           - Electronic Code Book(ECB)
           - Cipher Block Chaining (CBC)
           - Counter mode (CTR)
           - Cipher Block Chaining (CBC)
           - Counter mode (CTR)
           - Galois/counter mode (GCM)
           - Counter with Cipher Block Chaining-Message(CCM)
    [..]  Three processing functions are available:
      (+) Polling mode : HAL__Ent & HAL__Det
      (+) Interrupt mode : HAL__Ent_IT & HAL__Det_IT
      (+) DMA mode : HAL__Ent_DMA & HAL__Det_DMA

@endverbatim
  * @{
  */


/**
  * @brief  Ention mode.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Input: Pointer to the input buffer (plaintext)
  * @param  Size: Length of the plaintext buffer in word.
  * @param  Output: Pointer to the output buffer(ciphertext)
  * @param  Timeout: Specify Timeout value
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__Ent(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output,
                                   uint32_t Timeout)
{
  uint32_t algo;
  HAL_StatusTypeDef status;

  if (h->State == HAL__STATE_READY)
  {
    /* Change state Busy */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /*  Reset InCount, OutCount and Initialize pInBuffPtr and pOutBuffPtr parameters*/
    h->InCount = 0U;
    h->OutCount = 0U;
    h->pInBuffPtr = Input;
    h->pOutBuffPtr = Output;

    /*  Calculate Size parameter in Byte*/
    if (h->Init.DataWidthUnit == _DATAWIDTHUNIT_WORD)
    {
      h->Size = Size * 4U;
    }
    else
    {
      h->Size = Size;
    }

#if defined ()
    /* Set Ention operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_ALGODIR, _OPERATINGMODE_ENT);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_ALGOMODE;

    switch (algo)
    {
      case _DES_ECB:
      case _DES_CBC:
      case _TDES_ECB:
      case _TDES_CBC:

        /*Set Key */
        h->Instance->K1LR = *(uint32_t *)(h->Init.pKey);
        h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 1);
        if ((h->Init.Algorithm == _TDES_ECB) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 2);
          h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 3);
          h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 4);
          h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 5);
        }

        /*Set Initialization Vector (IV)*/
        if ((h->Init.Algorithm == _DES_CBC) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
          h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
        }

        /* Flush FIFO */
        HAL__FIFO_FLUSH(h);

        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Start DES/TDES ention process */
        status = _TDES_Process(h, Timeout);
        break;

      case __ECB:
      case __CBC:
      case __CTR:

        /*  ention */
        status = __Ent(h, Timeout);
        break;
#if defined (_CR_ALGOMODE__GCM)
      case __GCM:

        /*  GCM ention */
        status = _GCM_Process(h, Timeout);

        break;

      case __CCM:

        /*  CCM ention */
        status = _CCM_Process(h, Timeout);
        break;
#endif /* GCM CCM defined*/
      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        return HAL_ERROR;
    }

#else /**/

    /* Set the operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_ENT);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_CHMOD;

    switch (algo)
    {

      case __ECB:
      case __CBC:
      case __CTR:

        /*  ention */
        status = __Ent(h, Timeout);
        break;

      case __GCM_GMAC:

        /*  GCM ention */
        status = _GCM_Process(h, Timeout) ;
        break;

      case __CCM:

        /*  CCM ention */
        status = _CCM_Process(h, Timeout);
        break;

      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        return HAL_ERROR;
    }
#endif /*end  or  */

    if (status == HAL_OK)
    {
      /* Change the  peripheral state */
      h->State = HAL__STATE_READY;

      /* Process unlocked */
      __HAL_UNLOCK(h);
    }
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
  * @brief  Detion mode.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Input: Pointer to the input buffer (ciphertext )
  * @param  Size: Length of the plaintext buffer in word.
  * @param  Output: Pointer to the output buffer(plaintext)
  * @param  Timeout: Specify Timeout value
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__Det(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output,
                                   uint32_t Timeout)
{
  HAL_StatusTypeDef status;
  uint32_t algo;

  if (h->State == HAL__STATE_READY)
  {
    /* Change state Busy */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /*  Reset InCount, OutCount and Initialize pInBuffPtr and pOutBuffPtr  parameters*/
    h->InCount = 0U;
    h->OutCount = 0U;
    h->pInBuffPtr = Input;
    h->pOutBuffPtr = Output;

    /*  Calculate Size parameter in Byte*/
    if (h->Init.DataWidthUnit == _DATAWIDTHUNIT_WORD)
    {
      h->Size = Size * 4U;
    }
    else
    {
      h->Size = Size;
    }

#if defined ()

    /* Set Detion operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_ALGODIR, _OPERATINGMODE_DET);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_ALGOMODE;

    switch (algo)
    {
      case _DES_ECB:
      case _DES_CBC:
      case _TDES_ECB:
      case _TDES_CBC:

        /*Set Key */
        h->Instance->K1LR = *(uint32_t *)(h->Init.pKey);
        h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 1);
        if ((h->Init.Algorithm == _TDES_ECB) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 2);
          h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 3);
          h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 4);
          h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 5);
        }

        /*Set Initialization Vector (IV)*/
        if ((h->Init.Algorithm == _DES_CBC) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
          h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
        }

        /* Flush FIFO */
        HAL__FIFO_FLUSH(h);

        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Start DES/TDES detion process */
        status = _TDES_Process(h, Timeout);

        break;

      case __ECB:
      case __CBC:
      case __CTR:

        /*  detion */
        status = __Det(h, Timeout);
        break;
#if defined (_CR_ALGOMODE__GCM)
      case __GCM:

        /*  GCM detion */
        status = _GCM_Process(h, Timeout) ;
        break;

      case __CCM:

        /*  CCM detion */
        status = _CCM_Process(h, Timeout);
        break;
#endif /* GCM CCM defined*/
      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        return HAL_ERROR;
    }

#else /**/

    /* Set Detion operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_DET);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_CHMOD;

    switch (algo)
    {

      case __ECB:
      case __CBC:
      case __CTR:

        /*  detion */
        status = __Det(h, Timeout);
        break;

      case __GCM_GMAC:

        /*  GCM detion */
        status = _GCM_Process(h, Timeout) ;
        break;

      case __CCM:

        /*  CCM detion */
        status = _CCM_Process(h, Timeout);
        break;

      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        return HAL_ERROR;
    }
#endif /* End  or  */

    if (status == HAL_OK)
    {
      /* Change the  peripheral state */
      h->State = HAL__STATE_READY;

      /* Process unlocked */
      __HAL_UNLOCK(h);
    }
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
  * @brief  Ention in interrupt mode.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Input: Pointer to the input buffer (plaintext)
  * @param  Size: Length of the plaintext buffer in word
  * @param  Output: Pointer to the output buffer(ciphertext)
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__Ent_IT(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output)
{
  uint32_t algo;
  HAL_StatusTypeDef status = HAL_OK;

  if (h->State == HAL__STATE_READY)
  {
    /* Change state Busy */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /*  Reset InCount, OutCount and Initialize pInBuffPtr and pOutBuffPtr parameters*/
    h->InCount = 0U;
    h->OutCount = 0U;
    h->pInBuffPtr = Input;
    h->pOutBuffPtr = Output;

    /*  Calculate Size parameter in Byte*/
    if (h->Init.DataWidthUnit == _DATAWIDTHUNIT_WORD)
    {
      h->Size = Size * 4U;
    }
    else
    {
      h->Size = Size;
    }

#if defined ()

    /* Set ention operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_ALGODIR, _OPERATINGMODE_ENT);

    /* algo get algorithm selected */
    algo = (h->Instance->CR & _CR_ALGOMODE);

    switch (algo)
    {
      case _DES_ECB:
      case _DES_CBC:
      case _TDES_ECB:
      case _TDES_CBC:

        /*Set Key */
        h->Instance->K1LR = *(uint32_t *)(h->Init.pKey);
        h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 1);
        if ((h->Init.Algorithm == _TDES_ECB) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 2);
          h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 3);
          h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 4);
          h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 5);
        }
        /* Set the Initialization Vector*/
        if ((h->Init.Algorithm == _DES_CBC) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
          h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
        }

        /* Flush FIFO */
        HAL__FIFO_FLUSH(h);

        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Enable interrupts */
        __HAL__ENABLE_IT(h, _IT_INI | _IT_OUTI);

        /* Enable  to start DES/TDES process*/
        __HAL__ENABLE(h);
        break;

      case __ECB:
      case __CBC:
      case __CTR:

        status = __Ent_IT(h);
        break;
#if defined (_CR_ALGOMODE__GCM)
      case __GCM:

        status = _GCM_Process_IT(h) ;
        break;

      case __CCM:

        status = _CCM_Process_IT(h);
        break;
#endif /* GCM CCM defined*/
      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }

#else /*  */

    /* Set ention operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_ENT);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_CHMOD;

    switch (algo)
    {
      case __ECB:
      case __CBC:
      case __CTR:

        /*  ention */
        status = __Ent_IT(h);
        break;

      case __GCM_GMAC:

        /*  GCM ention */
        status = _GCM_Process_IT(h) ;
        break;

      case __CCM:

        /*  CCM ention */
        status = _CCM_Process_IT(h);
        break;

      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }
#endif /*end  or */

  }
  else
  {
    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
    status =  HAL_ERROR;
  }

  /* Return function status */
  return status;
}

/**
  * @brief  Detion in itnterrupt mode.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Input: Pointer to the input buffer (ciphertext )
  * @param  Size: Length of the plaintext buffer in word.
  * @param  Output: Pointer to the output buffer(plaintext)
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__Det_IT(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output)
{
  uint32_t algo;
  HAL_StatusTypeDef status = HAL_OK;

  if (h->State == HAL__STATE_READY)
  {
    /* Change state Busy */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /*  Reset InCount, OutCount and Initialize pInBuffPtr and pOutBuffPtr parameters*/
    h->InCount = 0U;
    h->OutCount = 0U;
    h->pInBuffPtr = Input;
    h->pOutBuffPtr = Output;

    /*  Calculate Size parameter in Byte*/
    if (h->Init.DataWidthUnit == _DATAWIDTHUNIT_WORD)
    {
      h->Size = Size * 4U;
    }
    else
    {
      h->Size = Size;
    }

#if defined ()

    /* Set detion operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_ALGODIR, _OPERATINGMODE_DET);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_ALGOMODE;

    switch (algo)
    {
      case _DES_ECB:
      case _DES_CBC:
      case _TDES_ECB:
      case _TDES_CBC:

        /*Set Key */
        h->Instance->K1LR = *(uint32_t *)(h->Init.pKey);
        h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 1);
        if ((h->Init.Algorithm == _TDES_ECB) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 2);
          h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 3);
          h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 4);
          h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 5);
        }

        /* Set the Initialization Vector*/
        if ((h->Init.Algorithm == _DES_CBC) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
          h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
        }
        /* Flush FIFO */
        HAL__FIFO_FLUSH(h);

        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Enable interrupts */
        __HAL__ENABLE_IT(h, _IT_INI | _IT_OUTI);

        /* Enable  and start DES/TDES process*/
        __HAL__ENABLE(h);

        break;

      case __ECB:
      case __CBC:
      case __CTR:

        /*  detion */
        status = __Det_IT(h);
        break;
#if defined (_CR_ALGOMODE__GCM)
      case __GCM:

        /*  GCM detion */
        status = _GCM_Process_IT(h) ;
        break;

      case __CCM:

        /*  CCMdetion */
        status = _CCM_Process_IT(h);
        break;
#endif /* GCM CCM defined*/
      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }

#else /**/

    /* Set detion operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_DET);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_CHMOD;

    switch (algo)
    {
      case __ECB:
      case __CBC:
      case __CTR:

        /*  detion */
        status = __Det_IT(h);
        break;

      case __GCM_GMAC:

        /*  GCM detion */
        status = _GCM_Process_IT(h) ;
        break;

      case __CCM:

        /*  CCM detion */
        status = _CCM_Process_IT(h);
        break;

      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }
#endif /* End  or  */

  }
  else
  {
    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
    status =  HAL_ERROR;
  }

  /* Return function status */
  return status;
}

/**
  * @brief  Ention in DMA mode.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Input: Pointer to the input buffer (plaintext)
  * @param  Size: Length of the plaintext buffer in word.
  * @param  Output: Pointer to the output buffer(ciphertext)
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__Ent_DMA(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output)
{
  uint32_t algo;
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->State == HAL__STATE_READY)
  {
    /* Change state Busy */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /*  Reset InCount, OutCount and Initialize pInBuffPtr and pOutBuffPtr parameters*/
    h->InCount = 0U;
    h->OutCount = 0U;
    h->pInBuffPtr = Input;
    h->pOutBuffPtr = Output;

    /*  Calculate Size parameter in Byte*/
    if (h->Init.DataWidthUnit == _DATAWIDTHUNIT_WORD)
    {
      h->Size = Size * 4U;
    }
    else
    {
      h->Size = Size;
    }

#if defined ()

    /* Set ention operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_ALGODIR, _OPERATINGMODE_ENT);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_ALGOMODE;

    switch (algo)
    {
      case _DES_ECB:
      case _DES_CBC:
      case _TDES_ECB:
      case _TDES_CBC:

        /*Set Key */
        h->Instance->K1LR = *(uint32_t *)(h->Init.pKey);
        h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 1);
        if ((h->Init.Algorithm == _TDES_ECB) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 2);
          h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 3);
          h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 4);
          h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 5);
        }

        /* Set the Initialization Vector*/
        if ((h->Init.Algorithm == _DES_CBC) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
          h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
        }

        /* Flush FIFO */
        HAL__FIFO_FLUSH(h);

        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Start DMA process transfer for DES/TDES */
        _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), ((uint16_t)(h->Size) / 4U),
                          (uint32_t)(h->pOutBuffPtr));
        break;

      case __ECB:
      case __CBC:
      case __CTR:

        if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
        {
          if (h->KeyIVConfig == 1U)
          {
            /* If the Key and IV configuration has to be done only once
            and if it has already been done, skip it */
            DoKeyIVConfig = 0U;
          }
          else
          {
            /* If the Key and IV configuration has to be done only once
            and if it has not been done already, do it and set KeyIVConfig
            to keep track it won't have to be done again next time */
            h->KeyIVConfig = 1U;
          }
        }

        if (DoKeyIVConfig == 1U)
        {
          /*  Set the Key*/
          _SetKey(h, h->Init.KeySize);

          /* Set the Initialization Vector*/
          if (h->Init.Algorithm != __ECB)
          {
            h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
            h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1U);
            h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2U);
            h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3U);
          }
        } /* if (DoKeyIVConfig == 1U) */

        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Start DMA process transfer for  */
        _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), ((uint16_t)(h->Size) / 4U),
                          (uint32_t)(h->pOutBuffPtr));
        break;
#if defined (_CR_ALGOMODE__GCM)
      case __GCM:
        /*  GCM ention */
        status = _GCM_Process_DMA(h) ;
        break;

      case __CCM:
        /*  CCM ention */
        status = _CCM_Process_DMA(h);
        break;
#endif /* GCM CCM defined*/
      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }

#else /**/
    /* Set ention operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_ENT);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_CHMOD;

    switch (algo)
    {

      case __ECB:
      case __CBC:
      case __CTR:

        if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
        {
          if (h->KeyIVConfig == 1U)
          {
            /* If the Key and IV configuration has to be done only once
            and if it has already been done, skip it */
            DoKeyIVConfig = 0U;
          }
          else
          {
            /* If the Key and IV configuration has to be done only once
            and if it has not been done already, do it and set KeyIVConfig
            to keep track it won't have to be done again next time */
            h->KeyIVConfig = 1U;
          }
        }

        if (DoKeyIVConfig == 1U)
        {
          /*  Set the Key*/
          _SetKey(h, h->Init.KeySize);

          /* Set the Initialization Vector*/
          if (h->Init.Algorithm != __ECB)
          {
            h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
            h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
            h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
            h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);
          }
        } /* if (DoKeyIVConfig == 1U) */
        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Start DMA process transfer for  */
        _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr),
                          (h->Size / 4U), (uint32_t)(h->pOutBuffPtr));
        break;

      case __GCM_GMAC:
        /*  GCM ention */
        status = _GCM_Process_DMA(h) ;
        break;

      case __CCM:
        /*  CCM ention */
        status = _CCM_Process_DMA(h);
        break;

      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }
#endif /* End  or  */

  }
  else
  {
    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
    status =  HAL_ERROR;
  }

  /* Return function status */
  return status;
}

/**
  * @brief  Detion in DMA mode.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Input: Pointer to the input buffer (ciphertext )
  * @param  Size: Length of the plaintext buffer in word
  * @param  Output: Pointer to the output buffer(plaintext)
  * @retval HAL status
  */
HAL_StatusTypeDef HAL__Det_DMA(_HandleTypeDef *h, uint32_t *Input, uint16_t Size, uint32_t *Output)
{
  uint32_t algo;
  HAL_StatusTypeDef status = HAL_OK;

  if (h->State == HAL__STATE_READY)
  {

    /* Change state Busy */
    h->State = HAL__STATE_BUSY;

    /* Process locked */
    __HAL_LOCK(h);

    /*  Reset InCount, OutCount and Initialize pInBuffPtr, pOutBuffPtr and Size parameters*/
    h->InCount = 0U;
    h->OutCount = 0U;
    h->pInBuffPtr = Input;
    h->pOutBuffPtr = Output;

    /*  Calculate Size parameter in Byte*/
    if (h->Init.DataWidthUnit == _DATAWIDTHUNIT_WORD)
    {
      h->Size = Size * 4U;
    }
    else
    {
      h->Size = Size;
    }

#if defined ()

    /* Set detion operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_ALGODIR, _OPERATINGMODE_DET);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_ALGOMODE;

    switch (algo)
    {
      case _DES_ECB:
      case _DES_CBC:
      case _TDES_ECB:
      case _TDES_CBC:

        /*Set Key */
        h->Instance->K1LR = *(uint32_t *)(h->Init.pKey);
        h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 1);
        if ((h->Init.Algorithm == _TDES_ECB) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 2);
          h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 3);
          h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 4);
          h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 5);
        }

        /* Set the Initialization Vector*/
        if ((h->Init.Algorithm == _DES_CBC) || (h->Init.Algorithm == _TDES_CBC))
        {
          h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
          h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
        }

        /* Flush FIFO */
        HAL__FIFO_FLUSH(h);

        /* Set the phase */
        h->Phase = _PHASE_PROCESS;

        /* Start DMA process transfer for DES/TDES */
        _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), ((uint16_t)(h->Size) / 4U),
                          (uint32_t)(h->pOutBuffPtr));
        break;

      case __ECB:
      case __CBC:
      case __CTR:

        /*  detion */
        status = __Det_DMA(h);
        break;
#if defined (_CR_ALGOMODE__GCM)
      case __GCM:
        /*  GCM detion */
        status = _GCM_Process_DMA(h) ;
        break;

      case __CCM:
        /*  CCM detion */
        status = _CCM_Process_DMA(h);
        break;
#endif /* GCM CCM defined*/
      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }

#else /**/

    /* Set detion operating mode*/
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_DET);

    /* algo get algorithm selected */
    algo = h->Instance->CR & _CR_CHMOD;

    switch (algo)
    {

      case __ECB:
      case __CBC:
      case __CTR:

        /*  detion */
        status = __Det_DMA(h);
        break;

      case __GCM_GMAC:
        /*  GCM detion */
        status = _GCM_Process_DMA(h) ;
        break;

      case __CCM:
        /*  CCM detion */
        status = _CCM_Process_DMA(h);
        break;

      default:
        h->ErrorCode |= HAL__ERROR_NOT_SUPPORTED;
        /* Change the  peripheral state */
        h->State = HAL__STATE_READY;
        /* Process unlocked */
        __HAL_UNLOCK(h);
        status =  HAL_ERROR;
        break;
    }
#endif /* End  or  */
  }
  else
  {
    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
    status =  HAL_ERROR;
  }

  /* Return function status */
  return status;
}

/**
  * @}
  */

/** @defgroup _Exported_Functions_Group3  IRQ handler management
  *  @brief    IRQ handler.
  *
@verbatim
  ==============================================================================
                #####  IRQ handler management #####
  ==============================================================================
[..]  This section provides  IRQ handler and callback functions.
      (+) HAL__IRQHandler  interrupt request
      (+) HAL__InCpltCallback input data transfer complete callback
      (+) HAL__OutCpltCallback output data transfer complete callback
      (+) HAL__ErrorCallback   error callback
      (+) HAL__GetState return the  state
      (+) HAL__GetError return the  error code
@endverbatim
  * @{
  */

/**
  * @brief  This function handles tographic interrupt request.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval None
  */
void HAL__IRQHandler(_HandleTypeDef *h)
{

#if defined ()

  uint32_t itstatus = h->Instance->MISR;

  if ((itstatus & (_IT_INI | _IT_OUTI)) != 0U)
  {
    if ((h->Init.Algorithm == _DES_ECB) || (h->Init.Algorithm == _DES_CBC)
        || (h->Init.Algorithm == _TDES_ECB) || (h->Init.Algorithm == _TDES_CBC))
    {
      _TDES_IT(h); /* DES or TDES*/
    }
    else if ((h->Init.Algorithm == __ECB) || (h->Init.Algorithm == __CBC)
             || (h->Init.Algorithm == __CTR))
    {
      __IT(h); /**/
    }
#if defined (_CR_ALGOMODE__GCM)
    else if ((h->Init.Algorithm == __GCM) || (h->Init.Algorithm == _CR_ALGOMODE__CCM))
    {
      /* if header phase */
      if ((h->Instance->CR & _PHASE_HEADER) == _PHASE_HEADER)
      {
        _GCMCCM_SetHeaderPhase_IT(h);
      }
      else  /* if payload phase */
      {
        _GCMCCM_SetPayloadPhase_IT(h);
      }
    }
#endif /* GCM CCM defined*/
    else
    {
      /* Nothing to do */
    }
  }

#else /**/
  if (__HAL__GET_FLAG(h, _IT_CCF) != RESET)
  {
    if (__HAL__GET_IT_SOURCE(h, _IT_CCFIE) != RESET)
    {

      /* Clear computation complete flag */
      __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

      if (h->Init.Algorithm == __GCM_GMAC)
      {

        /* if header phase */
        if ((h->Instance->CR & _PHASE_HEADER) == _PHASE_HEADER)
        {
          _GCMCCM_SetHeaderPhase_IT(h);
        }
        else  /* if payload phase */
        {
          _GCMCCM_SetPayloadPhase_IT(h);
        }
      }
      else if (h->Init.Algorithm == __CCM)
      {
        /* if header phase */
        if (h->Init.HeaderSize >=  h->HeaderCount)
        {
          _GCMCCM_SetHeaderPhase_IT(h);
        }
        else   /* if payload phase */
        {
          _GCMCCM_SetPayloadPhase_IT(h);
        }
      }
      else  /*  Algorithm ECB,CBC or CTR*/
      {
        __IT(h);
      }
    }
  }
  /* Check if error occurred */
  if (__HAL__GET_IT_SOURCE(h, _IT_ERRIE) != RESET)
  {
    /* If write Error occurred */
    if (__HAL__GET_FLAG(h, _IT_WRERR) != RESET)
    {
      h->ErrorCode |= HAL__ERROR_WRITE;
    }
    /* If read Error occurred */
    if (__HAL__GET_FLAG(h, _IT_RDERR) != RESET)
    {
      h->ErrorCode |= HAL__ERROR_READ;
    }
  }
#endif /* End  or  */
}

/**
  * @brief  Return the  error code.
  * @param  h : pointer to a _HandleTypeDef structure that contains
  *                 the configuration information for the   IP
  * @retval  error code
  */
uint32_t HAL__GetError(_HandleTypeDef *h)
{
  return h->ErrorCode;
}

/**
  * @brief  Returns the  state.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @retval HAL state
  */
HAL__STATETypeDef HAL__GetState(_HandleTypeDef *h)
{
  return h->State;
}

/**
  * @brief  Input FIFO transfer completed callback.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @retval None
  */
__weak void HAL__InCpltCallback(_HandleTypeDef *h)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(h);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL__InCpltCallback can be implemented in the user file
   */
}

/**
  * @brief  Output FIFO transfer completed callback.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @retval None
  */
__weak void HAL__OutCpltCallback(_HandleTypeDef *h)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(h);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL__OutCpltCallback can be implemented in the user file
   */
}

/**
  * @brief   error callback.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @retval None
  */
__weak void HAL__ErrorCallback(_HandleTypeDef *h)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(h);

  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL__ErrorCallback could be implemented in the user file
   */
}
/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/
/** @addtogroup _Private_Functions
  * @{
  */

#if defined ()

/**
  * @brief  Ention in ECB/CBC Algorithm with DES/TDES standard.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Timeout: specify Timeout value
  * @retval HAL status
  */
static HAL_StatusTypeDef _TDES_Process(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t temp[2];  /* Temporary OutBuff */
  uint16_t incount; /* Temporary InCount Value */
  uint16_t outcount;  /* Temporary OutCount Value */
  uint32_t i;

  /* Enable  */
  __HAL__ENABLE(h);
  /*Temporary OutCount Value*/
  outcount = h->OutCount;

  /*Start processing*/
  while ((h->InCount < (h->Size / 4U)) && (outcount < (h->Size / 4U)))
  {
    /* Temporary InCount Value */
    incount = h->InCount;
    /* Write plain data and get cipher data */
    if (((h->Instance->SR & _FLAG_IFNF) != 0x0U) && (incount < (h->Size / 4U)))
    {
      /* Write the input block in the IN FIFO */
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
    }

    /* Wait for OFNE flag to be raised */
    if (_WaitOnOFNEFlag(h, Timeout) != HAL_OK)
    {
      /* Disable the  peripheral clock */
      __HAL__DISABLE(h);

      /* Change state & errorCode*/
      h->ErrorCode |= HAL__ERROR_TIMEOUT;
      h->State = HAL__STATE_READY;

      /* Process unlocked */
      __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1)
      /*Call registered error callback*/
      h->ErrorCallback(h);
#else
      /*Call legacy weak error callback*/
      HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }

    /*Temporary OutCount Value*/
    outcount = h->OutCount;

    if (((h->Instance->SR & _FLAG_OFNE) != 0x0U) && (outcount < (h->Size / 4U)))
    {
      /* Read the output block from the Output FIFO and put them in temporary Buffer
         then get OutBuff from temporary buffer */
      for (i = 0U; i < 2U; i++)
      {
        temp[i] = h->Instance->DOUT;
      }
      i = 0U;
      while (((h->OutCount < ((h->Size) / 4U))) && (i < 2U))
      {
        *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
        h->OutCount++;
        i++;
      }
    }
    /*Temporary OutCount Value*/
    outcount = h->OutCount;
  }
  /* Disable  */
  __HAL__DISABLE(h);
  /* Change the  state */
  h->State = HAL__STATE_READY;

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief   block input/output data handling under interruption with DES/TDES standard.
  * @note   The function is called under interruption only, once
  *         interruptions have been enabled by _Det_IT() and _Ent_IT().
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @retval none
  */
static void _TDES_IT(_HandleTypeDef *h)
{
  uint32_t temp[2];  /* Temporary OutBuff */
  uint32_t i;

  if (h->State == HAL__STATE_BUSY)
  {
    if (__HAL__GET_IT(h, _IT_INI) != 0x0U)
    {
      if (__HAL__GET_FLAG(h, _FLAG_INRIS) != 0x0U)
      {
        /* Write input block in the IN FIFO */
        h->Instance->DIN = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
        h->Instance->DIN = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;

        if (h->InCount == ((uint16_t)(h->Size) / 4U))
        {
          /* Disable interruption */
          __HAL__DISABLE_IT(h, _IT_INI);
          /* Call the input data transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1U)
          /*Call registered Input complete callback*/
          h->InCpltCallback(h);
#else
          /*Call legacy weak Input complete callback*/
          HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
        }
      }
    }
    if (__HAL__GET_IT(h, _IT_OUTI) != 0x0U)
    {
      if (__HAL__GET_FLAG(h, _FLAG_OUTRIS) != 0x0U)
      {
        /* Read the output block from the Output FIFO and put them in temporary Buffer
           then get OutBuff from temporary buffer  */
        for (i = 0U; i < 2U; i++)
        {
          temp[i] = h->Instance->DOUT;
        }
        i = 0U;
        while (((h->OutCount < ((h->Size) / 4U))) && (i < 2U))
        {
          *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
          h->OutCount++;
          i++;
        }
        if (h->OutCount == ((uint16_t)(h->Size) / 4U))
        {
          /* Disable interruption */
          __HAL__DISABLE_IT(h, _IT_OUTI);

          /* Disable  */
          __HAL__DISABLE(h);

          /* Process unlocked */
          __HAL_UNLOCK(h);

          /* Change the  state */
          h->State = HAL__STATE_READY;
          /* Call output transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
          /*Call registered Output complete callback*/
          h->OutCpltCallback(h);
#else
          /*Call legacy weak Output complete callback*/
          HAL__OutCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
        }
      }
    }
  }
  else
  {
    /* Process unlocked */
    __HAL_UNLOCK(h);
    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }
}

#endif /*  */

/**
  * @brief  Ention in ECB/CBC & CTR Algorithm with  Standard
  * @param  h: pointer to a _HandleTypeDef structure
  * @param  Timeout: specify Timeout value
  * @retval HAL status
  */
static HAL_StatusTypeDef __Ent(_HandleTypeDef *h, uint32_t Timeout)
{
  uint16_t outcount;  /* Temporary OutCount Value */
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
    }
  }

  if (DoKeyIVConfig == 1U)
  {

    /*  Set the Key*/
    _SetKey(h, h->Init.KeySize);

    if (h->Init.Algorithm != __ECB)
    {
      /* Set the Initialization Vector*/
#if defined ()
      h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);
#else /*  */
      h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);
#endif /* End  or  */
    }
  } /* if (DoKeyIVConfig == 1U) */

  /* Set the phase */
  h->Phase = _PHASE_PROCESS;

  /* Enable  */
  __HAL__ENABLE(h);

  /*Temporary OutCount Value*/
  outcount = h->OutCount;

  while ((h->InCount < (h->Size / 4U)) && (outcount < (h->Size / 4U)))
  {
    /* Write plain Ddta and get cipher data */
    __ProcessData(h, Timeout);
    /*Temporary OutCount Value*/
    outcount = h->OutCount;
  }

  /* Disable  */
  __HAL__DISABLE(h);

  /* Change the  state */
  h->State = HAL__STATE_READY;

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Ention in ECB/CBC & CTR mode with  Standard using interrupt mode
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
static HAL_StatusTypeDef __Ent_IT(_HandleTypeDef *h)
{
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
    }
  }

  if (DoKeyIVConfig == 1U)
  {
    /*  Set the Key*/
    _SetKey(h, h->Init.KeySize);

    if (h->Init.Algorithm != __ECB)
    {
      /* Set the Initialization Vector*/
#if defined ()
      h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);

#else /*  */
      h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);
#endif /* End  or  */
    }
  } /* if (DoKeyIVConfig == 1U) */

  /* Set the phase */
  h->Phase = _PHASE_PROCESS;

  if (h->Size != 0U)
  {
#if defined ()

    /* Enable computation complete flag and error interrupts */
    __HAL__ENABLE_IT(h, _IT_CCFIE | _IT_ERRIE);

    /* Enable  */
    __HAL__ENABLE(h);

    /* Increment the pointer before writing the input block in the IN FIFO to make sure that
       when Computation Completed IRQ fires, the h->InCount has always a consistent value
       and it is ready for the next operation. */
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));

#else /*  */

    /* Enable interrupts */
    __HAL__ENABLE_IT(h, _IT_INI | _IT_OUTI);

    /* Enable  */
    __HAL__ENABLE(h);

#endif /*  End  or   */
  }
  else
  {
    /* Change the  state */
    h->State = HAL__STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(h);
  }

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Detion in ECB/CBC & CTR mode with  Standard
  * @param  h: pointer to a _HandleTypeDef structure
  * @param  Timeout: Specify Timeout value
  * @retval HAL status
  */
static HAL_StatusTypeDef __Det(_HandleTypeDef *h, uint32_t Timeout)
{
  uint16_t outcount;  /* Temporary OutCount Value */
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
    }
  }

  if (DoKeyIVConfig == 1U)
  {
    /*  Key preparation for ECB/CBC */
    if (h->Init.Algorithm != __CTR)
    {
#if defined ()
      if (h->AutoKeyDerivation == DISABLE)/*Mode 2 Key preparation*/
      {
        /* Set key preparation for detion operating mode*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_KEYDERIVATION);

        /*  Set the Key*/
        _SetKey(h, h->Init.KeySize);

        /* Enable  */
        __HAL__ENABLE(h);

        /* Wait for CCF flag to be raised */
        if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
        {
          /* Disable the  peripheral clock */
          __HAL__DISABLE(h);

          /* Change state & error code*/
          h->ErrorCode |= HAL__ERROR_TIMEOUT;
          h->State = HAL__STATE_READY;

          /* Process unlocked */
          __HAL_UNLOCK(h);
          return HAL_ERROR;
        }
        /* Clear CCF Flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

        /* Return to detion operating mode(Mode 3)*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_DET);
      }
      else /*Mode 4 : detion & Key preparation*/
      {
        /*  Set the Key*/
        _SetKey(h, h->Init.KeySize);

        /* Set detion & Key preparation operating mode*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_KEYDERIVATION_DET);
      }
#else /*  */
      /* change ALGOMODE to key preparation for detion*/
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, _CR_ALGOMODE__KEY);

      /*  Set the Key*/
      _SetKey(h, h->Init.KeySize);

      /* Enable  */
      __HAL__ENABLE(h);

      /* Wait for BUSY flag to be raised */
      if (_WaitOnBUSYFlag(h, Timeout) != HAL_OK)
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
      /* Turn back to ALGOMODE of the configuration */
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, h->Init.Algorithm);

#endif /* End  or   */
    }
    else  /*Algorithm CTR */
    {
      /*  Set the Key*/
      _SetKey(h, h->Init.KeySize);
    }

    /* Set IV */
    if (h->Init.Algorithm != __ECB)
    {
      /* Set the Initialization Vector*/
#if defined ()
      h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);
#else /*  */
      h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);
#endif /* End  or  */
    }
  } /* if (DoKeyIVConfig == 1U) */
  /* Set the phase */
  h->Phase = _PHASE_PROCESS;

  /* Enable  */
  __HAL__ENABLE(h);

  /*Temporary OutCount Value*/
  outcount = h->OutCount;

  while ((h->InCount < (h->Size / 4U)) && (outcount < (h->Size / 4U)))
  {
    /* Write plain data and get cipher data */
    __ProcessData(h, Timeout);
    /*Temporary OutCount Value*/
    outcount = h->OutCount;
  }

  /* Disable  */
  __HAL__DISABLE(h);

  /* Change the  state */
  h->State = HAL__STATE_READY;

  /* Return function status */
  return HAL_OK;
}
/**
  * @brief  Detion in ECB/CBC & CTR mode with  Standard using interrupt mode
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
static HAL_StatusTypeDef __Det_IT(_HandleTypeDef *h)
{
  __IO uint32_t count = 0U;
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
    }
  }

  if (DoKeyIVConfig == 1U)
  {
    /*  Key preparation for ECB/CBC */
    if (h->Init.Algorithm != __CTR)
    {
#if defined ()
      if (h->AutoKeyDerivation == DISABLE)/*Mode 2 Key preparation*/
      {
        /* Set key preparation for detion operating mode*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_KEYDERIVATION);

        /*  Set the Key*/
        _SetKey(h, h->Init.KeySize);

        /* Enable  */
        __HAL__ENABLE(h);

        /* Wait for CCF flag to be raised */
        count = _TIMEOUT_KEYPREPARATION;
        do
        {
          count-- ;
          if (count == 0U)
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
        } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));

        /* Clear CCF Flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

        /* Return to detion operating mode(Mode 3)*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_DET);
      }
      else /*Mode 4 : detion & key preparation*/
      {
        /*  Set the Key*/
        _SetKey(h, h->Init.KeySize);

        /* Set detion & key preparation operating mode*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_KEYDERIVATION_DET);
      }
#else /*  */

      /* change ALGOMODE to key preparation for detion*/
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, _CR_ALGOMODE__KEY);

      /*  Set the Key*/
      _SetKey(h, h->Init.KeySize);

      /* Enable  */
      __HAL__ENABLE(h);

      /* Wait for BUSY flag to be raised */
      count = _TIMEOUT_KEYPREPARATION;
      do
      {
        count-- ;
        if (count == 0U)
        {
          /* Change state */
          h->ErrorCode |= HAL__ERROR_TIMEOUT;
          h->State = HAL__STATE_READY;

          /* Process unlocked */
          __HAL_UNLOCK(h);
          return HAL_ERROR;
        }
      } while (HAL_IS_BIT_SET(h->Instance->SR, _FLAG_BUSY));

      /* Turn back to ALGOMODE of the configuration */
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, h->Init.Algorithm);

#endif /* End  or  */
    }

    else  /*Algorithm CTR */
    {
      /*  Set the Key*/
      _SetKey(h, h->Init.KeySize);
    }

    /* Set IV */
    if (h->Init.Algorithm != __ECB)
    {
      /* Set the Initialization Vector*/
#if defined ()
      h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);
#else /*  */
      h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);
#endif /* End  or  */
    }
  } /* if (DoKeyIVConfig == 1U) */

  /* Set the phase */
  h->Phase = _PHASE_PROCESS;
  if (h->Size != 0U)
  {

#if defined ()

    /* Enable computation complete flag and error interrupts */
    __HAL__ENABLE_IT(h, _IT_CCFIE | _IT_ERRIE);

    /* Enable  */
    __HAL__ENABLE(h);

    /* Increment the pointer before writing the input block in the IN FIFO to make sure that
       when Computation Completed IRQ fires, the h->InCount has always a consistent value
       and it is ready for the next operation. */
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + (h->InCount - 1U));

#else /*  */

    /* Enable interrupts */
    __HAL__ENABLE_IT(h, _IT_INI | _IT_OUTI);

    /* Enable  */
    __HAL__ENABLE(h);

#endif /* End  or  */
  }
  else
  {
    /* Process locked */
    __HAL_UNLOCK(h);

    /* Change the  state */
    h->State = HAL__STATE_READY;
  }

  /* Return function status */
  return HAL_OK;
}
/**
  * @brief  Detion in ECB/CBC & CTR mode with  Standard using DMA mode
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
static HAL_StatusTypeDef __Det_DMA(_HandleTypeDef *h)
{
  __IO uint32_t count = 0U;
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
    }
  }
  if (DoKeyIVConfig == 1U)
  {
    /*  Key preparation for ECB/CBC */
    if (h->Init.Algorithm != __CTR)
    {
#if defined ()
      if (h->AutoKeyDerivation == DISABLE)/*Mode 2 key preparation*/
      {
        /* Set key preparation for detion operating mode*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_KEYDERIVATION);

        /*  Set the Key*/
        _SetKey(h, h->Init.KeySize);

        /* Enable  */
        __HAL__ENABLE(h);

        /* Wait for CCF flag to be raised */
        count = _TIMEOUT_KEYPREPARATION;
        do
        {
          count-- ;
          if (count == 0U)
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
        } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));

        /* Clear CCF Flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

        /* Return to detion operating mode(Mode 3)*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_DET);
      }
      else /*Mode 4 : detion & key preparation*/
      {
        /*  Set the Key*/
        _SetKey(h, h->Init.KeySize);

        /* Set detion & Key preparation operating mode*/
        MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_KEYDERIVATION_DET);
      }
#else /*  */
      /* change ALGOMODE to key preparation for detion*/
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, _CR_ALGOMODE__KEY);

      /*  Set the Key*/
      _SetKey(h, h->Init.KeySize);

      /* Enable  */
      __HAL__ENABLE(h);

      /* Wait for BUSY flag to be raised */
      count = _TIMEOUT_KEYPREPARATION;
      do
      {
        count-- ;
        if (count == 0U)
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
      } while (HAL_IS_BIT_SET(h->Instance->SR, _FLAG_BUSY));

      /* Turn back to ALGOMODE of the configuration */
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, h->Init.Algorithm);

#endif /* End  or   */
    }
    else  /*Algorithm CTR */
    {
      /*  Set the Key*/
      _SetKey(h, h->Init.KeySize);
    }

    if (h->Init.Algorithm != __ECB)
    {
      /* Set the Initialization Vector*/
#if defined ()
      h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);
#else /*  */
      h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
      h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
      h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
      h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);
#endif /* End  or   */
    }
  } /* if (DoKeyIVConfig == 1U) */

  /* Set the phase */
  h->Phase = _PHASE_PROCESS;

  if (h->Size != 0U)
  {
    /* Set the input and output addresses and start DMA transfer */
    _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), (h->Size / 4U), (uint32_t)(h->pOutBuffPtr));
  }
  else
  {
    /* Process unlocked */
    __HAL_UNLOCK(h);

    /* Change the  state */
    h->State = HAL__STATE_READY;
  }

  /* Return function status */
  return HAL_OK;
}


/**
  * @brief  DMA  input data process complete callback.
  * @param  hdma: DMA handle
  * @retval None
  */
static void _DMAInCplt(DMA_HandleTypeDef *hdma)
{
  _HandleTypeDef *h = (_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

  /* Disable the DMA transfer for input FIFO request by resetting the DIEN bit
  in the DMACR register */
#if defined ()
  h->Instance->DMACR &= (uint32_t)(~_DMACR_DIEN);

#else /*  */
  CLEAR_BIT(h->Instance->CR, _CR_DMAINEN);

  /* Tiny2, No output on CCM , unlock should be done when input data process complete */
  if ((h->Init.Algorithm & __CCM) == __CCM)
  {
    /* Clear CCF flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

    /* Change the  state to ready */
    h->State = HAL__STATE_READY;

    /* Process Unlocked */
    __HAL_UNLOCK(h);
  }
#endif /* End  or  */

  /* Call input data transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
  /*Call registered Input complete callback*/
  h->InCpltCallback(h);
#else
  /*Call legacy weak Input complete callback*/
  HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
}

/**
  * @brief  DMA  output data process complete callback.
  * @param  hdma: DMA handle
  * @retval None
  */
static void _DMAOutCplt(DMA_HandleTypeDef *hdma)
{
  _HandleTypeDef *h = (_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

  /* Disable the DMA transfer for output FIFO request by resetting
  the DOEN bit in the DMACR register */

#if defined ()

  h->Instance->DMACR &= (uint32_t)(~_DMACR_DOEN);
#if defined (_CR_ALGOMODE__GCM)
  if ((h->Init.Algorithm & __GCM) != __GCM)
  {
    /* Disable   (not allowed in  GCM)*/
    __HAL__DISABLE(h);
  }

#else /*NO GCM CCM */
  /* Disable  */
  __HAL__DISABLE(h);
#endif /* GCM CCM defined*/
#else /*  */

  CLEAR_BIT(h->Instance->CR, _CR_DMAOUTEN);

  /* Clear CCF flag */
  __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

  if ((h->Init.Algorithm & __GCM_GMAC) != __GCM_GMAC)
  {
    /* Disable  (not allowed in  GCM)*/
    __HAL__DISABLE(h);
  }
#endif /* End  or  */

  /* Change the  state to ready */
  h->State = HAL__STATE_READY;

  /* Process unlocked */
  __HAL_UNLOCK(h);
  /* Call output data transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
  /*Call registered Output complete callback*/
  h->OutCpltCallback(h);
#else
  /*Call legacy weak Output complete callback*/
  HAL__OutCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
}

/**
  * @brief  DMA  communication error callback.
  * @param  hdma: DMA handle
  * @retval None
  */
static void _DMAError(DMA_HandleTypeDef *hdma)
{
  _HandleTypeDef *h = (_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

  /* Change the  peripheral state */
  h->State = HAL__STATE_READY;

  /* DMA error code field */
  h->ErrorCode |= HAL__ERROR_DMA;

#if defined ()

  /* Clear CCF flag */
  __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

#endif /*  */

  /* Call error callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
  /*Call registered error callback*/
  h->ErrorCallback(h);
#else
  /*Call legacy weak error callback*/
  HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
}

/**
  * @brief  Set the DMA configuration and start the DMA transfer
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  inputaddr: address of the input buffer
  * @param  Size: size of the input buffer, must be a multiple of 16.
  * @param  outputaddr: address of the output buffer
  * @retval None
  */
static void _SetDMAConfig(_HandleTypeDef *h, uint32_t inputaddr, uint16_t Size, uint32_t outputaddr)
{
  /* Set the  DMA transfer complete callback */
  h->hdmain->XferCpltCallback = _DMAInCplt;

  /* Set the DMA input error callback */
  h->hdmain->XferErrorCallback = _DMAError;

  /* Set the  DMA transfer complete callback */
  h->hdmaout->XferCpltCallback = _DMAOutCplt;

  /* Set the DMA output error callback */
  h->hdmaout->XferErrorCallback = _DMAError;

#if defined ()

  /* Enable  */
  __HAL__ENABLE(h);

  /* Enable the input DMA Stream */
  if (HAL_DMA_Start_IT(h->hdmain, inputaddr, (uint32_t)&h->Instance->DIN, Size) != HAL_OK)
  {
    /* DMA error code field */
    h->ErrorCode |= HAL__ERROR_DMA;

    /* Call error callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }
  /* Enable the output DMA Stream */
  if (HAL_DMA_Start_IT(h->hdmaout, (uint32_t)&h->Instance->DOUT, outputaddr, Size) != HAL_OK)
  {
    /* DMA error code field */
    h->ErrorCode |= HAL__ERROR_DMA;

    /* Call error callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }
  /* Enable In/Out DMA request */
  h->Instance->DMACR = _DMACR_DOEN | _DMACR_DIEN;

#else /*  */

  if (((h->Init.Algorithm & __GCM_GMAC) != __GCM_GMAC)
      && ((h->Init.Algorithm & __CCM) != __CCM))
  {
    /* Enable  (not allowed in  GCM & CCM)*/
    __HAL__ENABLE(h);
  }

  /* Enable the DMA input stream */
  if (HAL_DMA_Start_IT(h->hdmain, inputaddr, (uint32_t)&h->Instance->DINR, Size) != HAL_OK)
  {
    /* DMA error code field */
    h->ErrorCode |= HAL__ERROR_DMA;

    /* Call error callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }
  /* Enable the DMA output stream */
  if (HAL_DMA_Start_IT(h->hdmaout, (uint32_t)&h->Instance->DOUTR, outputaddr, Size) != HAL_OK)
  {
    /* DMA error code field */
    h->ErrorCode |= HAL__ERROR_DMA;

    /* Call error callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }
  /*2v1.1.1 : CCM authentication : no init phase, only header and final phase */
  /* Enable In and Out DMA requests */
  if ((h->Init.Algorithm & __CCM) == __CCM)
  {
    /* Enable only In DMA requests for CCM*/
    SET_BIT(h->Instance->CR, (_CR_DMAINEN));
  }
  else
  {
    /* Enable In and Out DMA requests */
    SET_BIT(h->Instance->CR, (_CR_DMAINEN | _CR_DMAOUTEN));
  }
#endif /* End  or  */
}

/**
  * @brief  Process Data: Write Input data in polling mode and used in  functions.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Timeout: Specify Timeout value
  * @retval None
  */
static void __ProcessData(_HandleTypeDef *h, uint32_t Timeout)
{

  uint32_t temp[4];  /* Temporary OutBuff */
  uint32_t i;
#if defined ()
  uint16_t incount;  /* Temporary InCount Value */
  uint16_t outcount;  /* Temporary OutCount Value */
#endif /*  */

#if defined ()

  /*Temporary OutCount Value*/
  incount = h->InCount;

  if (((h->Instance->SR & _FLAG_IFNF) != 0x0U) && (incount < (h->Size / 4U)))
  {
    /* Write the input block in the IN FIFO */
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
  }

  /* Wait for OFNE flag to be raised */
  if (_WaitOnOFNEFlag(h, Timeout) != HAL_OK)
  {
    /* Disable the  peripheral clock */
    __HAL__DISABLE(h);

    /* Change state & error code*/
    h->ErrorCode |= HAL__ERROR_TIMEOUT;
    h->State = HAL__STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }

  /*Temporary OutCount Value*/
  outcount = h->OutCount;

  if (((h->Instance->SR & _FLAG_OFNE) != 0x0U) && (outcount < (h->Size / 4U)))
  {
    /* Read the output block from the Output FIFO and put them in temporary buffer
       then get OutBuff from temporary buffer  */
    for (i = 0U; i < 4U; i++)
    {
      temp[i] = h->Instance->DOUT;
    }
    i = 0U;
    while (((h->OutCount < ((h->Size) / 4U))) && (i < 4U))
    {
      *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
      h->OutCount++;
      i++;
    }
  }

#else /*  */

  /* Write the input block in the IN FIFO */
  h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
  h->InCount++;
  h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
  h->InCount++;
  h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
  h->InCount++;
  h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
  h->InCount++;

  /* Wait for CCF flag to be raised */
  if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
  {
    /* Disable the  peripheral clock */
    __HAL__DISABLE(h);

    /* Change state */
    h->ErrorCode |= HAL__ERROR_TIMEOUT;
    h->State = HAL__STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }

  /* Clear CCF Flag */
  __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

  /* Read the output block from the output FIFO and put them in temporary buffer
     then get OutBuff from temporary buffer*/
  for (i = 0U; i < 4U; i++)
  {
    temp[i] = h->Instance->DOUTR;
  }
  i = 0U;
  while ((h->OutCount < ((h->Size + 3U) / 4U)) && (i < 4U))
  {
    *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
    h->OutCount++;
    i++;
  }
#endif /* End  or  */
}

/**
  * @brief  Handle  block input/output data handling under interruption.
  * @note   The function is called under interruption only, once
  *         interruptions have been enabled by HAL__Ent_IT or HAL__Det_IT.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @retval HAL status
  */
static void __IT(_HandleTypeDef *h)
{
  uint32_t temp[4];  /* Temporary OutBuff */
  uint32_t i;
#if defined ()
  uint16_t incount; /* Temporary InCount Value */
  uint16_t outcount;  /* Temporary OutCount Value */
#endif /*  */

  if (h->State == HAL__STATE_BUSY)
  {
#if defined ()

    /*Temporary OutCount Value*/
    incount = h->InCount;
    if (((h->Instance->SR & _FLAG_IFNF) != 0x0U) && (incount < (h->Size / 4U)))
    {
      /* Write the input block in the IN FIFO */
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      if (h->InCount == ((uint16_t)(h->Size) / 4U))
      {
        /* Disable interrupts */
        __HAL__DISABLE_IT(h, _IT_INI);

        /* Call the input data transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
        /*Call registered Input complete callback*/
        h->InCpltCallback(h);
#else
        /*Call legacy weak Input complete callback*/
        HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
      }
    }
    /*Temporary OutCount Value*/
    outcount = h->OutCount;

    if (((h->Instance->SR & _FLAG_OFNE) != 0x0U) && (outcount < (h->Size / 4U)))
    {
      /* Read the output block from the output FIFO and put them in temporary buffer
         then get OutBuff from temporary buffer  */
      for (i = 0U; i < 4U; i++)
      {
        temp[i] = h->Instance->DOUT;
      }
      i = 0U;
      while (((h->OutCount < ((h->Size) / 4U))) && (i < 4U))
      {
        *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
        h->OutCount++;
        i++;
      }
      if (h->OutCount == ((uint16_t)(h->Size) / 4U))
      {
        /* Disable interrupts */
        __HAL__DISABLE_IT(h, _IT_OUTI);

        /* Change the  state */
        h->State = HAL__STATE_READY;

        /* Disable  */
        __HAL__DISABLE(h);

        /* Process unlocked */
        __HAL_UNLOCK(h);

        /* Call Output transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
        /*Call registered Output complete callback*/
        h->OutCpltCallback(h);
#else
        /*Call legacy weak Output complete callback*/
        HAL__OutCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
      }
    }
#else /**/

    /* Read the output block from the output FIFO and put them in temporary buffer
       then get OutBuff from temporary buffer*/
    for (i = 0U; i < 4U; i++)
    {
      temp[i] = h->Instance->DOUTR;
    }
    i = 0U;
    while ((h->OutCount < ((h->Size + 3U) / 4U)) && (i < 4U))
    {
      *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
      h->OutCount++;
      i++;
    }

    if (h->OutCount == (h->Size / 4U))
    {
      /* Disable Computation Complete flag and errors interrupts */
      __HAL__DISABLE_IT(h, _IT_CCFIE | _IT_ERRIE);

      /* Change the  state */
      h->State = HAL__STATE_READY;

      /* Disable  */
      __HAL__DISABLE(h);

      /* Process Unlocked */
      __HAL_UNLOCK(h);

      /* Call Output transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
      /*Call registered Output complete callback*/
      h->OutCpltCallback(h);
#else
      /*Call legacy weak Output complete callback*/
      HAL__OutCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }
    else
    {
      /* Write the input block in the IN FIFO */
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;

      if (h->InCount == (h->Size / 4U))
      {
        /* Call Input transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1U)
        /*Call registered Input complete callback*/
        h->InCpltCallback(h);
#else
        /*Call legacy weak Input complete callback*/
        HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
      }
    }
#endif /* End  or   */

  }
  else
  {
    /* Busy error code field */
    h->ErrorCode |= HAL__ERROR_BUSY;
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }
}

/**
  * @brief  Writes Key in Key registers.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  KeySize: Size of Key
  * @retval None
  */
static void _SetKey(_HandleTypeDef *h, uint32_t KeySize)
{
#if defined ()

  switch (KeySize)
  {
    case _KEYSIZE_256B:
      h->Instance->K0LR = *(uint32_t *)(h->Init.pKey);
      h->Instance->K0RR = *(uint32_t *)(h->Init.pKey + 1);
      h->Instance->K1LR = *(uint32_t *)(h->Init.pKey + 2);
      h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 3);
      h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 4);
      h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 5);
      h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 6);
      h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 7);
      break;
    case _KEYSIZE_192B:
      h->Instance->K1LR = *(uint32_t *)(h->Init.pKey);
      h->Instance->K1RR = *(uint32_t *)(h->Init.pKey + 1);
      h->Instance->K2LR = *(uint32_t *)(h->Init.pKey + 2);
      h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 3);
      h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 4);
      h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 5);
      break;
    case _KEYSIZE_128B:
      h->Instance->K2LR = *(uint32_t *)(h->Init.pKey);
      h->Instance->K2RR = *(uint32_t *)(h->Init.pKey + 1);
      h->Instance->K3LR = *(uint32_t *)(h->Init.pKey + 2);
      h->Instance->K3RR = *(uint32_t *)(h->Init.pKey + 3);

      break;
    default:
      break;
  }
#else /**/
  switch (KeySize)
  {
    case _KEYSIZE_256B:
      h->Instance->KEYR7 = *(uint32_t *)(h->Init.pKey);
      h->Instance->KEYR6 = *(uint32_t *)(h->Init.pKey + 1);
      h->Instance->KEYR5 = *(uint32_t *)(h->Init.pKey + 2);
      h->Instance->KEYR4 = *(uint32_t *)(h->Init.pKey + 3);
      h->Instance->KEYR3 = *(uint32_t *)(h->Init.pKey + 4);
      h->Instance->KEYR2 = *(uint32_t *)(h->Init.pKey + 5);
      h->Instance->KEYR1 = *(uint32_t *)(h->Init.pKey + 6);
      h->Instance->KEYR0 = *(uint32_t *)(h->Init.pKey + 7);
      break;
    case _KEYSIZE_128B:
      h->Instance->KEYR3 = *(uint32_t *)(h->Init.pKey);
      h->Instance->KEYR2 = *(uint32_t *)(h->Init.pKey + 1);
      h->Instance->KEYR1 = *(uint32_t *)(h->Init.pKey + 2);
      h->Instance->KEYR0 = *(uint32_t *)(h->Init.pKey + 3);

      break;
    default:
      break;
  }
#endif /* End  or   */
}

#if defined (_CR_ALGOMODE__GCM)|| defined ()
/**
  * @brief  Ention/Detion process in  GCM mode and prepare the authentication TAG
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Timeout: Timeout duration
  * @retval HAL status
  */
static HAL_StatusTypeDef _GCM_Process(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t tickstart;
  uint32_t wordsize = (uint32_t)(h->Size) / 4U ;
  uint16_t outcount;  /* Temporary OutCount Value */
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
      h->SizesSum += h->Size; /* Compute message total payload length */
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
      h->SizesSum = h->Size; /* Merely store payload length */
    }
  }
  else
  {
    h->SizesSum = h->Size;
  }

  if (DoKeyIVConfig == 1U)
  {
    /*  Reset HeaderCount */
    h->HeaderCount = 0U;

    /****************************** Init phase **********************************/

    _SET_PHASE(h, _PHASE_INIT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

#if defined()

    /* Set the initialization vector and the counter : Initial Counter Block (ICB)*/
    h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
    h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
    h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
    h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /* Get tick */
    tickstart = HAL_GetTick();

    /*Wait for the EN bit to be cleared*/
    while ((h->Instance->CR & _CR_EN) == _CR_EN)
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

#else /*  */
    /* Workaround 1 : only .
    Datatype configuration must be 32 bits during Init phase. Only, after Init, and before re
    enabling the IP, datatype different from 32 bits can be configured.*/
    /* Select DATATYPE 32  */
    MODIFY_REG(h->Instance->CR, _CR_DATATYPE, _DATATYPE_32B);

    /* Set the initialization vector and the counter : Initial Counter Block (ICB)*/
    h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
    h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
    h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
    h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /* just wait for hash computation */
    if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
    {
      /* Change state */
      h->ErrorCode |= HAL__ERROR_TIMEOUT;
      h->State = HAL__STATE_READY;

      /* Process unlocked & return error */
      __HAL_UNLOCK(h);
      return HAL_ERROR;
    }
    /* Clear CCF flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

#endif /* End  or   */

    /************************ Header phase *************************************/

    if (_GCMCCM_SetHeaderPhase(h,  Timeout) != HAL_OK)
    {
      return HAL_ERROR;
    }

    /*************************Payload phase ************************************/

    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

#if defined()

    /* Disable the  peripheral */
    __HAL__DISABLE(h);

    /* Select payload phase once the header phase is performed */
    _SET_PHASE(h, _PHASE_PAYLOAD);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

#else /*  */

    /* Select payload phase once the header phase is performed */
    _SET_PHASE(h, _PHASE_PAYLOAD);

#endif /* End  or   */
  } /* if (DoKeyIVConfig == 1U) */

  if ((h->Size % 16U) != 0U)
  {
    /* recalculate  wordsize */
    wordsize = ((wordsize / 4U) * 4U) ;
  }

  /* Get tick */
  tickstart = HAL_GetTick();
  /*Temporary OutCount Value*/
  outcount = h->OutCount;

  /* Write input data and get output Data */
  while ((h->InCount < wordsize) && (outcount < wordsize))
  {
    /* Write plain data and get cipher data */
    __ProcessData(h, Timeout);

    /*Temporary OutCount Value*/
    outcount = h->OutCount;

    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
      {
        /* Disable the  peripheral clock */
        __HAL__DISABLE(h);

        /* Change state & error code */
        h->ErrorCode |= HAL__ERROR_TIMEOUT;
        h->State = HAL__STATE_READY;

        /* Process unlocked */
        __HAL_UNLOCK(h);
        return HAL_ERROR;
      }
    }
  }

  if ((h->Size % 16U) != 0U)
  {
    /*  Workaround 2 :  1 &  generates correct TAG for GCM mode only when input block size is multiple of
    128 bits. If lthe size of the last block of payload is inferior to 128 bits, when GCM ention
    is selected, then the TAG message will be wrong.*/
    _Workaround(h, Timeout);
  }

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Ention/Detion process in  GCM mode and prepare the authentication TAG in interrupt mode
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
static HAL_StatusTypeDef _GCM_Process_IT(_HandleTypeDef *h)
{
  __IO uint32_t count = 0U;
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */
#if defined()
  uint32_t loopcounter;
  uint32_t lastwordsize;
  uint32_t npblb;
#endif /*  */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
      h->SizesSum += h->Size; /* Compute message total payload length */
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
      h->SizesSum = h->Size; /* Merely store payload length */
    }
  }
  else
  {
    h->SizesSum = h->Size;
  }

  /* Configure Key, IV and process message (header and payload) */
  if (DoKeyIVConfig == 1U)
  {
    /*  Reset HeaderCount */
    h->HeaderCount = 0U;

    /******************************* Init phase *********************************/

    _SET_PHASE(h, _PHASE_INIT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

#if defined()
    /* Set the initialization vector and the counter : Initial Counter Block (ICB)*/
    h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
    h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
    h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
    h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Wait for the EN bit to be cleared*/
    count = _TIMEOUT_GCMCCMINITPHASE;
    do
    {
      count-- ;
      if (count == 0U)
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
    } while ((h->Instance->CR & _CR_EN) == _CR_EN);

#else /*  */

    /* Workaround 1 : only 
    Datatype configuration must be 32 bits during INIT phase. Only, after INIT, and before re
    enabling the IP, datatype different from 32 bits can be configured.*/
    /* Select DATATYPE 32  */
    MODIFY_REG(h->Instance->CR, _CR_DATATYPE, _DATATYPE_32B);

    /* Set the initialization vector and the counter : Initial Counter Block (ICB)*/
    h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
    h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
    h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
    h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /* just wait for hash computation */
    count = _TIMEOUT_GCMCCMINITPHASE;
    do
    {
      count-- ;
      if (count == 0U)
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
    } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));

    /* Clear CCF flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

#endif /* End  or  */

    /***************************** Header phase *********************************/

#if defined()

    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

    /* Enable interrupts */
    __HAL__ENABLE_IT(h, _IT_INI);

    /* Enable  */
    __HAL__ENABLE(h);

#else /*  */

    /* Workaround 1: only  , before re-enabling the IP, datatype can be configured*/
    MODIFY_REG(h->Instance->CR, _CR_DATATYPE, h->Init.DataType);

    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

    /* Enable computation complete flag and error interrupts */
    __HAL__ENABLE_IT(h, _IT_CCFIE | _IT_ERRIE);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    if (h->Init.HeaderSize == 0U) /*header phase is  skipped*/
    {
      /* Set the phase */
      h->Phase = _PHASE_PROCESS;

      /* Select payload phase once the header phase is performed */
      MODIFY_REG(h->Instance->CR, _CR_GCMPH, _PHASE_PAYLOAD);

      /* Write the payload Input block in the IN FIFO */
      if (h->Size == 0U)
      {
        /* Disable interrupts */
        __HAL__DISABLE_IT(h, _IT_CCFIE | _IT_ERRIE);

        /* Change the  state */
        h->State = HAL__STATE_READY;

        /* Process unlocked */
        __HAL_UNLOCK(h);
      }
      else if (h->Size >= 16U)
      {
        h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
        h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
        h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
        h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
        if (h->InCount == (h->Size / 4U))
        {
          /* Call Input transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
          /*Call registered Input complete callback*/
          h->InCpltCallback(h);
#else
          /*Call legacy weak Input complete callback*/
          HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
        }
      }
      else /* Size < 16Bytes  : first block is the last block*/
      {
        /* Workaround not implemented*/
        /* Size should be %4  otherwise Tag will  be incorrectly generated for GCM Ention:
        Workaround is implemented in polling mode, so if last block of
        payload <128bit don't use _Ent_IT otherwise TAG is incorrectly generated for GCM Ention. */

        /* Compute the number of padding bytes in last block of payload */
        npblb = 16U - (uint32_t)(h->Size);

        /* Number of valid words (lastwordsize) in last block */
        if ((npblb % 4U) == 0U)
        {
          lastwordsize = (16U - npblb) / 4U;
        }
        else
        {
          lastwordsize = ((16U - npblb) / 4U) + 1U;
        }

        /*  last block optionally pad the data with zeros*/
        for (loopcounter = 0U; loopcounter < lastwordsize ; loopcounter++)
        {
          h->Instance->DINR = *(uint32_t *)(h->pInBuffPtr + h->InCount);
          h->InCount++;
        }
        while (loopcounter < 4U)
        {
          /* pad the data with zeros to have a complete block */
          h->Instance->DINR = 0x0U;
          loopcounter++;
        }
      }
    }
    else if ((h->Init.HeaderSize) < 4U)
    {
      for (loopcounter = 0U; loopcounter < h->Init.HeaderSize ; loopcounter++)
      {
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
      }
      while (loopcounter < 4U)
      {
        /* pad the data with zeros to have a complete block */
        h->Instance->DINR = 0x0U;
        loopcounter++;
      }
      /* Set the phase */
      h->Phase = _PHASE_PROCESS;

      /* Select payload phase once the header phase is performed */
      _SET_PHASE(h, _PHASE_PAYLOAD);

      /* Call Input transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
      /*Call registered Input complete callback*/
      h->InCpltCallback(h);
#else
      /*Call legacy weak Input complete callback*/
      HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }
    else if ((h->Init.HeaderSize) >= 4U)
    {
      /* Write the input block in the IN FIFO */
      h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
      h->HeaderCount++;
      h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
      h->HeaderCount++;
      h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
      h->HeaderCount++;
      h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
      h->HeaderCount++;
    }
    else
    {
      /* Nothing to do */
    }

#endif /* End  or  */
  } /* end of if (DoKeyIVConfig == 1U) */

  /* Return function status */
  return HAL_OK;
}


/**
  * @brief  Ention/Detion process in  GCM mode and prepare the authentication TAG using DMA
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
static HAL_StatusTypeDef _GCM_Process_DMA(_HandleTypeDef *h)
{
  __IO uint32_t count = 0U;
  uint32_t wordsize;
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
      h->SizesSum += h->Size; /* Compute message total payload length */
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
      h->SizesSum = h->Size; /* Merely store payload length */
    }
  }
  else
  {
    h->SizesSum = h->Size;
  }

  if (DoKeyIVConfig == 1U)
  {
    /*  Reset HeaderCount */
    h->HeaderCount = 0U;

    /*************************** Init phase ************************************/

    _SET_PHASE(h, _PHASE_INIT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

#if defined()
    /* Set the initialization vector and the counter : Initial Counter Block (ICB)*/
    h->Instance->IV0LR = *(uint32_t *)(h->Init.pInitVect);
    h->Instance->IV0RR = *(uint32_t *)(h->Init.pInitVect + 1);
    h->Instance->IV1LR = *(uint32_t *)(h->Init.pInitVect + 2);
    h->Instance->IV1RR = *(uint32_t *)(h->Init.pInitVect + 3);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Wait for the EN bit to be cleared*/
    count = _TIMEOUT_GCMCCMINITPHASE;
    do
    {
      count-- ;
      if (count == 0U)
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
    } while ((h->Instance->CR & _CR_EN) == _CR_EN);

#else /*  */

    /*Workaround 1 : only 
    Datatype configuration must be 32 bits during Init phase. Only, after Init, and before re
    enabling the IP, datatype different from 32 bits can be configured.*/
    /* Select DATATYPE 32  */
    MODIFY_REG(h->Instance->CR, _CR_DATATYPE, _DATATYPE_32B);

    /* Set the initialization vector and the counter : Initial Counter Block (ICB)*/
    h->Instance->IVR3 = *(uint32_t *)(h->Init.pInitVect);
    h->Instance->IVR2 = *(uint32_t *)(h->Init.pInitVect + 1);
    h->Instance->IVR1 = *(uint32_t *)(h->Init.pInitVect + 2);
    h->Instance->IVR0 = *(uint32_t *)(h->Init.pInitVect + 3);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /* just wait for hash computation */
    count = _TIMEOUT_GCMCCMINITPHASE;
    do
    {
      count-- ;
      if (count == 0U)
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
    } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));

    /* Clear CCF flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

#endif /* End  or  */

    /************************ Header phase *************************************/

    if (_GCMCCM_SetHeaderPhase_DMA(h) != HAL_OK)
    {
      return HAL_ERROR;
    }

    /************************ Payload phase ************************************/

    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

#if defined()

    /* Disable the  peripheral */
    __HAL__DISABLE(h);

#endif /*  */

    /* Select payload phase once the header phase is performed */
    _SET_PHASE(h, _PHASE_PAYLOAD);

  } /* if (DoKeyIVConfig == 1U) */

  if (h->Size != 0U)
  {
    /* 1 IP V < 2.2.1  Size should be %4 otherwise Tag will
    be incorrectly generated for GCM Ention:
    Workaround is implemented in polling mode, so if last block of
    payload <128bit don't use DMA mode otherwise TAG is incorrectly generated . */
    /* Set the input and output addresses and start DMA transfer */
    if ((h->Size % 16U) == 0U)
    {
      _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), (h->Size / 4U),
                        (uint32_t)(h->pOutBuffPtr));
    }
    else /*to compute last word<128bits, otherwise it will not be ented/deted */
    {
      wordsize = (uint32_t)(h->Size) + (16U - ((uint32_t)(h->Size) % 16U)) ;

      /* Set the input and output addresses and start DMA transfer, pOutBuffPtr size should be %4 */
      _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), ((uint16_t)wordsize / 4U),
                        (uint32_t)(h->pOutBuffPtr));
    }
  }
  else
  {
    /* Process unLocked */
    __HAL_UNLOCK(h);

    /* Change the  state and phase */
    h->State = HAL__STATE_READY;
  }

  /* Return function status */
  return HAL_OK;
}


/**
  * @brief   CCM ention/detion processing in polling mode
  *         for Tiny IP, no ent/det performed, only authentication preparation.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Timeout: Timeout duration
  * @retval HAL status
  */
static HAL_StatusTypeDef _CCM_Process(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t tickstart;
  uint32_t wordsize = (uint32_t)(h->Size) / 4U;
  uint16_t outcount;  /* Temporary OutCount Value */
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */
#if defined()
  uint32_t loopcounter;
  uint32_t npblb;
  uint32_t lastwordsize;
#endif /*  */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
      h->SizesSum += h->Size; /* Compute message total payload length */
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
      h->SizesSum = h->Size; /* Merely store payload length */
    }
  }
  else
  {
    h->SizesSum = h->Size;
  }

  if (DoKeyIVConfig == 1U)
  {

    /*  Reset HeaderCount */
    h->HeaderCount = 0U;

#if defined()

    /********************** Init phase ******************************************/

    _SET_PHASE(h, _PHASE_INIT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

    /* Set the initialization vector (IV) with CTR1 information */
    h->Instance->IV0LR = (h->Init.B0[0]) & _CCM_CTR1_0;
    h->Instance->IV0RR = h->Init.B0[1];
    h->Instance->IV1LR = h->Init.B0[2];
    h->Instance->IV1RR = (h->Init.B0[3] & _CCM_CTR1_1) |  _CCM_CTR1_2;


    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Write  B0 packet into _DIN Register*/
    if (h->Init.DataType == _DATATYPE_8B)
    {
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 1));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 2));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 3));
    }
    else if (h->Init.DataType == _DATATYPE_16B)
    {
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 1), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 2), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 3), 16);
    }
    else if (h->Init.DataType == _DATATYPE_1B)
    {
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 1));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 2));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 3));
    }
    else
    {
      h->Instance->DIN = *(uint32_t *)(h->Init.B0);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 1);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 2);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 3);
    }
    /* Get tick */
    tickstart = HAL_GetTick();

    /*Wait for the EN bit to be cleared*/
    while ((h->Instance->CR & _CR_EN) == _CR_EN)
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
#else /*  */
    /*2v1.1.1 : CCM authentication : no init phase, only header and final phase */
    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

    /* configured ention mode */
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_ENT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

    /* Set the initialization vector with zero values*/
    h->Instance->IVR3 = 0U;
    h->Instance->IVR2 = 0U;
    h->Instance->IVR1 = 0U;
    h->Instance->IVR0 = 0U;

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Write the B0 packet into _DIN*/
    h->Instance->DINR = *(uint32_t *)(h->Init.B0);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 1);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 2);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 3);

    /*  wait until the end of computation */
    if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
    {
      /* Change state */
      h->ErrorCode |= HAL__ERROR_TIMEOUT;
      h->State = HAL__STATE_READY;

      /* Process unlocked & return error */
      __HAL_UNLOCK(h);
      return HAL_ERROR;
    }
    /* Clear CCF flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

    /* From that point the whole message must be processed, first the Header then the payload.
    First the  Header block(B1) : associated data length expressed in bytes concatenated with Associated Data (A)*/

    if (h->Init.HeaderSize != 0U)
    {
      if ((h->Init.HeaderSize % 4U) == 0U)
      {
        /* HeaderSize %4, no padding */
        for (loopcounter = 0U; (loopcounter < h->Init.HeaderSize); loopcounter += 4U)
        {
          /* Write the Input block in the Data Input register */
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;

          if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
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
          /* Clear CCF Flag */
          __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
        }
      }
      else
      {
        /*Write Header block in the IN FIFO without last block */
        for (loopcounter = 0U; (loopcounter < ((h->Init.HeaderSize) - (h->Init.HeaderSize % 4U)));
             loopcounter += 4U)
        {
          /* Write the input block in the data input register */
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;

          if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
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
          /* Clear CCF Flag */
          __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
        }
        /*  Last block optionally pad the data with zeros*/
        for (loopcounter = 0U; (loopcounter < (h->Init.HeaderSize % 4U)); loopcounter++)
        {
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
        }
        while (loopcounter < 4U)
        {
          /* Pad the data with zeros to have a complete block */
          h->Instance->DINR = 0x0U;
          loopcounter++;
        }

        if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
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
        /* Clear CCF flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
      }
    }
  } /* if (DoKeyIVConfig == 1U) */
  /* Then the payload: cleartext payload (not the ciphertext payload).
  Write input Data, no output Data to get */
  if (h->Size != 0U)
  {
    if ((h->Size % 16U) != 0U)
    {
      /* recalculate  wordsize */
      wordsize = ((wordsize / 4U) * 4U) ;
    }

    /* Get tick */
    tickstart = HAL_GetTick();
    /*Temporary OutCount Value*/
    outcount = h->OutCount;

    while ((h->InCount < wordsize) && (outcount < wordsize))
    {
      /* Write plain data and get cipher data */
      __ProcessData(h, Timeout);

      /*Temporary OutCount Value*/
      outcount = h->OutCount;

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

    if ((h->Size % 16U) != 0U)
    {
      /* Compute the number of padding bytes in last block of payload */
      npblb = ((((uint32_t)(h->Size) / 16U) + 1U) * 16U) - (uint32_t)(h->Size);

      /* Number of valid words (lastwordsize) in last block */
      if ((npblb % 4U) == 0U)
      {
        lastwordsize = (16U - npblb) / 4U;
      }
      else
      {
        lastwordsize = ((16U - npblb) / 4U) + 1U;
      }
      /*  Last block optionally pad the data with zeros*/
      for (loopcounter = 0U; loopcounter < lastwordsize; loopcounter ++)
      {
        /* Write the last input block in the IN FIFO */
        h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
      }
      while (loopcounter < 4U)
      {
        /* Pad the data with zeros to have a complete block */
        h->Instance->DINR  = 0U;
        loopcounter++;
      }
      /* Wait for CCF flag to be raised */
      if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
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
      /* Clear CCF flag */
      __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

    }
  }
#endif /* End  or  */

#if defined()

    /************************* Header phase *************************************/
    /* Header block(B1) : associated data length expressed in bytes concatenated
    with Associated Data (A)*/

    if (_GCMCCM_SetHeaderPhase(h, Timeout) != HAL_OK)
    {
      return HAL_ERROR;
    }

    /********************** Payload phase ***************************************/

    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

    /* Disable the  peripheral */
    __HAL__DISABLE(h);

    /* Select payload phase once the header phase is performed */
    _SET_PHASE(h, _PHASE_PAYLOAD);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

  } /* if (DoKeyIVConfig == 1U) */

  if ((h->Size % 16U) != 0U)
  {
    /* recalculate  wordsize */
    wordsize = ((wordsize / 4U) * 4U) ;
  }
  /* Get tick */
  tickstart = HAL_GetTick();
  /*Temporary OutCount Value*/
  outcount = h->OutCount;

  /* Write input data and get output data */
  while ((h->InCount < wordsize) && (outcount < wordsize))
  {
    /* Write plain data and get cipher data */
    __ProcessData(h, Timeout);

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

  if ((h->Size % 16U) != 0U)
  {
    /*  Workaround :  1 generates correct TAG  during CCM detion
    only when ciphertext blocks size is multiple of 128 bits. If lthe size of
    the last block of payload is inferior to 128 bits, when CCM detion
    is selected, then the TAG message will be wrong.*/
    _Workaround(h, Timeout);
  }
#endif /*  */

  /* Return function status */
  return HAL_OK;
}

/**
  * @brief   CCM ention/detion process in interrupt mode
  *         for Tiny IP, no ent/det performed, only authentication preparation.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
static HAL_StatusTypeDef _CCM_Process_IT(_HandleTypeDef *h)
{
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */
#if defined()
  __IO uint32_t count = 0U;
#endif /*  */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
      h->SizesSum += h->Size; /* Compute message total payload length */
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
      h->SizesSum = h->Size; /* Merely store payload length */
    }
  }
  else
  {
    h->SizesSum = h->Size;
  }

  /* Configure Key, IV and process message (header and payload) */
  if (DoKeyIVConfig == 1U)
  {
    /*  Reset HeaderCount */
    h->HeaderCount = 0U;

#if defined()

    /************ Init phase ************/

    _SET_PHASE(h, _PHASE_INIT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

    /* Set the initialization vector (IV) with CTR1 information */
    h->Instance->IV0LR = (h->Init.B0[0]) & _CCM_CTR1_0;
    h->Instance->IV0RR = h->Init.B0[1];
    h->Instance->IV1LR = h->Init.B0[2];
    h->Instance->IV1RR = (h->Init.B0[3] & _CCM_CTR1_1) |  _CCM_CTR1_2;

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Write the B0 packet into _DIN Register*/
    if (h->Init.DataType == _DATATYPE_8B)
    {
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 1));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 2));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 3));
    }
    else if (h->Init.DataType == _DATATYPE_16B)
    {
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 1), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 2), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 3), 16);
    }
    else if (h->Init.DataType == _DATATYPE_1B)
    {
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 1));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 2));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 3));
    }
    else
    {
      h->Instance->DIN = *(uint32_t *)(h->Init.B0);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 1);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 2);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 3);
    }
    /*Wait for the EN bit to be cleared*/
    count = _TIMEOUT_GCMCCMINITPHASE;
    do
    {
      count-- ;
      if (count == 0U)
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
    } while ((h->Instance->CR & _CR_EN) == _CR_EN);

    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

  } /* end of if (DoKeyIVConfig == 1U) */

  /* Enable interrupts */
  __HAL__ENABLE_IT(h, _IT_INI);

  /* Enable  */
  __HAL__ENABLE(h);

#else /*  */

    /*2v1.1.1 : CCM authentication : no init phase, only header and final phase */
    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

    /* configured mode and ention mode */
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_ENT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

    /* Set the initialization vector with zero values*/
    h->Instance->IVR3 = 0U;
    h->Instance->IVR2 = 0U;
    h->Instance->IVR1 = 0U;
    h->Instance->IVR0 = 0U;

    /* Enable interrupts */
    __HAL__ENABLE_IT(h, _IT_CCFIE | _IT_ERRIE);
    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Write the B0 packet into _DIN*/
    h->Instance->DINR = *(uint32_t *)(h->Init.B0);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 1);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 2);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 3);

  } /* end of if (DoKeyIVConfig == 1U) */
#endif /* End  or  */

  /* Return function status */
  return HAL_OK;
}
/**
  * @brief   CCM ention/detion process in DMA mode
  *         for Tiny IP, no ent/det performed, only authentication preparation.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval HAL status
  */
static HAL_StatusTypeDef _CCM_Process_DMA(_HandleTypeDef *h)
{
  uint32_t wordsize;
  __IO uint32_t count = 0U;
  uint32_t DoKeyIVConfig = 1U; /* By default, carry out peripheral Key and IV configuration */
#if defined()
  uint32_t loopcounter;
  uint32_t npblb;
  uint32_t lastwordsize;
#endif /*  */

  if (h->Init.KeyIVConfigSkip == _KEYIVCONFIG_ONCE)
  {
    if (h->KeyIVConfig == 1U)
    {
      /* If the Key and IV configuration has to be done only once
      and if it has already been done, skip it */
      DoKeyIVConfig = 0U;
      h->SizesSum += h->Size; /* Compute message total payload length */
    }
    else
    {
      /* If the Key and IV configuration has to be done only once
      and if it has not been done already, do it and set KeyIVConfig
      to keep track it won't have to be done again next time */
      h->KeyIVConfig = 1U;
      h->SizesSum = h->Size; /* Merely store payload length */
    }
  }
  else
  {
    h->SizesSum = h->Size;
  }

  if (DoKeyIVConfig == 1U)
  {

    /*  Reset HeaderCount */
    h->HeaderCount = 0U;

#if defined()

    /************************** Init phase **************************************/

    _SET_PHASE(h, _PHASE_INIT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

    /* Set the initialization vector (IV) with CTR1 information */
    h->Instance->IV0LR = (h->Init.B0[0]) & _CCM_CTR1_0;
    h->Instance->IV0RR = h->Init.B0[1];
    h->Instance->IV1LR = h->Init.B0[2];
    h->Instance->IV1RR = (h->Init.B0[3] & _CCM_CTR1_1) |  _CCM_CTR1_2;

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Write the B0 packet into _DIN Register*/
    if (h->Init.DataType == _DATATYPE_8B)
    {
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 1));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 2));
      h->Instance->DIN = __REV(*(uint32_t *)(h->Init.B0 + 3));
    }
    else if (h->Init.DataType == _DATATYPE_16B)
    {
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 1), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 2), 16);
      h->Instance->DIN = __ROR(*(uint32_t *)(h->Init.B0 + 3), 16);
    }
    else if (h->Init.DataType == _DATATYPE_1B)
    {
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 1));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 2));
      h->Instance->DIN = __RBIT(*(uint32_t *)(h->Init.B0 + 3));
    }
    else
    {
      h->Instance->DIN = *(uint32_t *)(h->Init.B0);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 1);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 2);
      h->Instance->DIN = *(uint32_t *)(h->Init.B0 + 3);
    }

    /*Wait for the EN bit to be cleared*/
    count = _TIMEOUT_GCMCCMINITPHASE;
    do
    {
      count-- ;
      if (count == 0U)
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
    } while ((h->Instance->CR & _CR_EN) == _CR_EN);

#else /*  */

    /*2v1.1.1 : CCM authentication : no init phase, only header and final phase */
    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

    /* configured ention mode */
    MODIFY_REG(h->Instance->CR, _CR_MODE, _OPERATINGMODE_ENT);

    /* Set the key */
    _SetKey(h, h->Init.KeySize);

    /* Set the initialization vector with zero values*/
    h->Instance->IVR3 = 0U;
    h->Instance->IVR2 = 0U;
    h->Instance->IVR1 = 0U;
    h->Instance->IVR0 = 0U;

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    /*Write the B0 packet into _DIN*/
    h->Instance->DINR = *(uint32_t *)(h->Init.B0);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 1);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 2);
    h->Instance->DINR = *(uint32_t *)(h->Init.B0 + 3);

    count = _TIMEOUT_GCMCCMINITPHASE;
    do
    {
      count-- ;
      if (count == 0U)
      {
        /* Disable the  peripheral clock */
        __HAL__DISABLE(h);

        /* Change state */
        h->ErrorCode |= HAL__ERROR_TIMEOUT;
        h->State = HAL__STATE_READY;

        /* Process Unlocked */
        __HAL_UNLOCK(h);
        return HAL_ERROR;
      }
    } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));
    /* Clear CCF flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

    /* From that point the whole message must be processed, first the Header then the payload.
    First the  Header block(B1) : associated data length expressed in bytes concatenated with Associated Data (A)*/

    if (h->Init.HeaderSize != 0U)
    {
      if ((h->Init.HeaderSize % 4U) == 0U)
      {
        /* HeaderSize %4, no padding */
        for (loopcounter = 0U; (loopcounter < h->Init.HeaderSize); loopcounter += 4U)
        {
          /* Write the Input block in the Data Input register */
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;

          /*  wait until the end of computation */
          count = _TIMEOUT_GCMCCMINITPHASE;
          do
          {
            count-- ;
            if (count == 0U)
            {
              /* Disable the  peripheral clock */
              __HAL__DISABLE(h);

              /* Change state */
              h->ErrorCode |= HAL__ERROR_TIMEOUT;
              h->State = HAL__STATE_READY;

              /* Process Unlocked */
              __HAL_UNLOCK(h);
              return HAL_ERROR;
            }
          } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));
          /* Clear CCF flag */
          __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
        }
      }
      else
      {
        /*Write Header block in the IN FIFO without last block */
        for (loopcounter = 0U; (loopcounter < ((h->Init.HeaderSize) - (h->Init.HeaderSize % 4U)));
             loopcounter += 4U)
        {
          /* Write the input block in the data input register */
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;

          count = _TIMEOUT_GCMCCMINITPHASE;
          do
          {
            count-- ;
            if (count == 0U)
            {
              /* Disable the  peripheral clock */
              __HAL__DISABLE(h);

              /* Change state */
              h->ErrorCode |= HAL__ERROR_TIMEOUT;
              h->State = HAL__STATE_READY;

              /* Process Unlocked */
              __HAL_UNLOCK(h);
              return HAL_ERROR;
            }
          } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));
          /* Clear CCF flag */
          __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
        }
        /*  Last block optionally pad the data with zeros*/
        for (loopcounter = 0U; (loopcounter < (h->Init.HeaderSize % 4U)); loopcounter++)
        {
          h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
          h->HeaderCount++ ;
        }
        while (loopcounter < 4U)
        {
          /* Pad the data with zeros to have a complete block */
          h->Instance->DINR = 0x0U;
          loopcounter++;
        }

        count = _TIMEOUT_GCMCCMINITPHASE;
        do
        {
          count-- ;
          if (count == 0U)
          {
            /* Disable the  peripheral clock */
            __HAL__DISABLE(h);

            /* Change state */
            h->ErrorCode |= HAL__ERROR_TIMEOUT;
            h->State = HAL__STATE_READY;

            /* Process Unlocked */
            __HAL_UNLOCK(h);
            return HAL_ERROR;
          }
        } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));
        /* Clear CCF flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
      }
    }
  } /* if (DoKeyIVConfig == 1U) */
  /* Then the payload: cleartext payload (not the ciphertext payload).
  Write input Data, no output Data to get */
  if (h->Size != 0U)
  {
    if (h->Size >= 16U)
    {
      if ((h->Size % 16U) == 0U)
      {
        _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), (h->Size / 4U),
                          (uint32_t)(h->pOutBuffPtr));
      }
      else /*to compute last word<128bits, otherwise it will not be ented/deted */
      {
        wordsize = (uint32_t)(h->Size) + (16U - ((uint32_t)(h->Size) % 16U)) ;

        /* Set the input and output addresses and start DMA transfer, pOutBuffPtr size should be %4 */
        _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), ((uint16_t)wordsize / 4U),
                          (uint32_t)(h->pOutBuffPtr));
      }
    }
    if ((h->Size < 16U) != 0U)
    {
      /* Compute the number of padding bytes in last block of payload */
      npblb = ((((uint32_t)(h->Size) / 16U) + 1U) * 16U) - (uint32_t)(h->Size);

      /* Number of valid words (lastwordsize) in last block */
      if ((npblb % 4U) == 0U)
      {
        lastwordsize = (16U - npblb) / 4U;
      }
      else
      {
        lastwordsize = ((16U - npblb) / 4U) + 1U;
      }
      /*  Last block optionally pad the data with zeros*/
      for (loopcounter = 0U; loopcounter < lastwordsize; loopcounter ++)
      {
        /* Write the last input block in the IN FIFO */
        h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
      }
      while (loopcounter < 4U)
      {
        /* Pad the data with zeros to have a complete block */
        h->Instance->DINR  = 0U;
        loopcounter++;
      }
      count = _TIMEOUT_GCMCCMINITPHASE;
      do
      {
        count-- ;
        if (count == 0U)
        {
          /* Disable the  peripheral clock */
          __HAL__DISABLE(h);

          /* Change state */
          h->ErrorCode |= HAL__ERROR_TIMEOUT;
          h->State = HAL__STATE_READY;

          /* Process Unlocked */
          __HAL_UNLOCK(h);
          return HAL_ERROR;
        }
      } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));
      /* Clear CCF flag */
      __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

      /* Process unlocked */
      __HAL_UNLOCK(h);

      /* Change the  state and phase */
      h->State = HAL__STATE_READY;
    }
  }
  else
  {
    /* Process unLocked */
    __HAL_UNLOCK(h);

    /* Change the  state and phase */
    h->State = HAL__STATE_READY;
  }
#endif /*  */
#if defined()
    /********************* Header phase *****************************************/

    if (_GCMCCM_SetHeaderPhase_DMA(h) != HAL_OK)
    {
      return HAL_ERROR;
    }

    /******************** Payload phase *****************************************/

    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

    /* Disable the  peripheral */
    __HAL__DISABLE(h);

    /* Select payload phase once the header phase is performed */
    _SET_PHASE(h, _PHASE_PAYLOAD);

  } /* if (DoKeyIVConfig == 1U) */
  if (h->Size != 0U)
  {
    /* Size should be %4  otherwise Tag will  be incorrectly generated for GCM Ention & CCM Detion
    Workaround is implemented in polling mode, so if last block of
    payload <128bit don't use HAL__GCM_DMA otherwise TAG is incorrectly generated for GCM Ention. */
    /* Set the input and output addresses and start DMA transfer */
    if ((h->Size % 16U) == 0U)
    {
      _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), h->Size / 4U, (uint32_t)(h->pOutBuffPtr));
    }
    else
    {
      wordsize = (uint32_t)(h->Size) + 16U - ((uint32_t)(h->Size) % 16U) ;

      /* Set the input and output addresses and start DMA transfer, pOutBuffPtr size should be %4*/
      _SetDMAConfig(h, (uint32_t)(h->pInBuffPtr), (uint16_t)wordsize / 4U,
                        (uint32_t)(h->pOutBuffPtr));
    }
  }
  else /*Size = 0*/
  {
    /* Process unlocked */
    __HAL_UNLOCK(h);

    /* Change the  state and phase */
    h->State = HAL__STATE_READY;
  }
#endif /*  */
  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Sets the payload phase in interrupt mode
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @retval state
  */
static void _GCMCCM_SetPayloadPhase_IT(_HandleTypeDef *h)
{
  uint32_t loopcounter;
  uint32_t temp[4];  /* Temporary OutBuff */
  uint32_t lastwordsize;
  uint32_t npblb;
  uint32_t i;
#if defined()
  uint16_t outcount;  /* Temporary OutCount Value */
#endif /*  */

  /***************************** Payload phase *******************************/

#if defined()
  if (h->Size == 0U)
  {
    /* Disable interrupts */
    __HAL__DISABLE_IT(h, _IT_INI | _IT_OUTI);

    /* Process unlocked */
    __HAL_UNLOCK(h);

    /* Change the  state */
    h->State = HAL__STATE_READY;
  }

  else if (((h->Size / 4U) - (h->InCount)) >= 4U)
  {
    /* Write the input block in the IN FIFO */
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    if (((h->Size / 4U) == h->InCount) && ((h->Size % 16U) == 0U))
    {
      /* Disable interrupts */
      __HAL__DISABLE_IT(h, _IT_INI);

      /* Call the input data transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1U)
      /*Call registered Input complete callback*/
      h->InCpltCallback(h);
#else
      /*Call legacy weak Input complete callback*/
      HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }
    if (h->OutCount < (h->Size / 4U))
    {
      /* Read the output block from the Output FIFO and put them in temporary buffer
         then get OutBuff from temporary buffer  */
      for (i = 0U; i < 4U; i++)
      {
        temp[i] = h->Instance->DOUT;
      }
      i = 0U;
      while (((h->OutCount < ((h->Size) / 4U))) && (i < 4U))
      {
        *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
        h->OutCount++;
        i++;
      }
      if (((h->Size / 4U) == h->OutCount) && ((h->Size % 16U) == 0U))
      {
        /* Disable interrupts */
        __HAL__DISABLE_IT(h, _IT_OUTI);

        /* Change the  state */
        h->State = HAL__STATE_READY;

        /* Disable  */
        __HAL__DISABLE(h);

        /* Process unlocked */
        __HAL_UNLOCK(h);

        /* Call output transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
        /*Call registered Output complete callback*/
        h->OutCpltCallback(h);
#else
        /*Call legacy weak Output complete callback*/
        HAL__OutCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
      }
    }
  }
  else if ((h->Size % 16U) != 0U)
  {
    /* Size should be %4 in word and %16 in byte  otherwise TAG will
    be incorrectly generated for GCM Ention & CCM Detion
    Workaround is implemented in polling mode, so if last block of
    payload <128bit don't use _GCM_Ent_IT otherwise TAG is incorrectly generated. */

    /* Compute the number of padding bytes in last block of payload */
    npblb = ((((uint32_t)(h->Size) / 16U) + 1U) * 16U) - (uint32_t)(h->Size);

    /* Number of valid words (lastwordsize) in last block */
    if ((npblb % 4U) == 0U)
    {
      lastwordsize = (16U - npblb) / 4U;
    }
    else
    {
      lastwordsize = ((16U - npblb) / 4U) + 1U;
    }

    /*  Last block optionally pad the data with zeros*/
    for (loopcounter = 0U; loopcounter < lastwordsize; loopcounter++)
    {
      h->Instance->DIN = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
    }
    while (loopcounter < 4U)
    {
      /* Pad the data with zeros to have a complete block */
      h->Instance->DIN = 0x0U;
      loopcounter++;
    }
    __HAL__DISABLE_IT(h, _IT_INI);

    if ((h->Instance->SR & _FLAG_OFNE) != 0x0U)
    {
      for (i = 0U; i < 4U; i++)
      {
        temp[i] = h->Instance->DOUT;
      }
      if (((h->Size) / 4U) == 0U)
      {
        for (i = 0U; i < ((uint32_t)(h->Size) % 4U); i++)
        {
          *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
          h->OutCount++;
        }
      }
      i = 0x0U;
      while (((h->OutCount < ((h->Size) / 4U))) && (i < 4U))
      {
        *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
        h->OutCount++;
        i++;
      }
    }
    if (h->OutCount >= (h->Size / 4U))
    {
      /* Disable interrupts */
      __HAL__DISABLE_IT(h, _IT_OUTI | _IT_INI);

      /* Change the  peripheral state */
      h->State = HAL__STATE_READY;

      /* Process unlocked */
      __HAL_UNLOCK(h);

      /* Call output transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
      /*Call registered Output complete callback*/
      h->OutCpltCallback(h);
#else
      /*Call legacy weak Output complete callback*/
      HAL__OutCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }
  }
  else
  {
    /* Nothing to do */
  }
#else /*  */

  /* Read the output block from the output FIFO and put them in temporary buffer
     then get OutBuff from temporary buffer*/
  for (i = 0U; i < 4U; i++)
  {
    temp[i] = h->Instance->DOUTR;
  }
  i = 0U;
  while ((h->OutCount < ((h->Size + 3U) / 4U)) && (i < 4U))
  {
    *(uint32_t *)(h->pOutBuffPtr + h->OutCount) = temp[i];
    h->OutCount++;
    i++;
  }
  /*Temporary OutCount Value*/
  outcount = h->OutCount;

  if ((h->OutCount >= (h->Size / 4U)) && ((outcount * 4U) >=  h->Size))
  {
    /* Disable computation complete flag and errors interrupts */
    __HAL__DISABLE_IT(h, _IT_CCFIE | _IT_ERRIE);

    /* Change the  state */
    h->State = HAL__STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(h);

    /* Call output transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
    /*Call registered Output complete callback*/
    h->OutCpltCallback(h);
#else
    /*Call legacy weak Output complete callback*/
    HAL__OutCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }

  else if (((h->Size / 4U) - (h->InCount)) >= 4U)
  {
    /* Write the input block in the IN FIFO */
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
    if ((h->InCount == (h->Size / 4U)) && ((h->Size % 16U) == 0U))
    {
      /* Call Input transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
      /*Call registered Input complete callback*/
      h->InCpltCallback(h);
#else
      /*Call legacy weak Input complete callback*/
      HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }
  }
  else /* Last block of payload < 128bit*/
  {
    /* Workaround not implemented, Size should be %4  otherwise Tag will  be incorrectly
    generated for GCM Ention & CCM Detion. Workaround is implemented in polling mode,
    so if last block of payload <128bit don't use _Ent_IT otherwise TAG is incorrectly
    generated for GCM Ention & CCM Detion. */

    /* Compute the number of padding bytes in last block of payload */
    npblb = ((((uint32_t)(h->Size) / 16U) + 1U) * 16U) - (uint32_t)(h->Size);

    /* Number of valid words (lastwordsize) in last block */
    if ((npblb % 4U) == 0U)
    {
      lastwordsize = (16U - npblb) / 4U;
    }
    else
    {
      lastwordsize = ((16U - npblb) / 4U) + 1U;
    }

    /*  Last block optionally pad the data with zeros*/
    for (loopcounter = 0U; loopcounter < lastwordsize; loopcounter++)
    {
      h->Instance->DINR = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
    }
    while (loopcounter < 4U)
    {
      /* pad the data with zeros to have a complete block */
      h->Instance->DINR = 0x0U;
      loopcounter++;
    }
  }
#endif /*  */

}


/**
  * @brief  Sets the header phase in polling mode
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module(Header & HeaderSize)
  * @param  Timeout: Timeout value
  * @retval state
  */
static HAL_StatusTypeDef _GCMCCM_SetHeaderPhase(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t loopcounter;
  uint32_t size_in_bytes;
  uint32_t tmp;
  uint32_t mask[12] = {0x0U, 0xFF000000U, 0xFFFF0000U, 0xFFFFFF00U,  /* 32-bit data type */
                       0x0U, 0x0000FF00U, 0x0000FFFFU, 0xFF00FFFFU,  /* 16-bit data type */
                       0x0U, 0x000000FFU, 0x0000FFFFU, 0x00FFFFFFU
                      }; /*  8-bit data type */

  /***************************** Header phase for GCM/GMAC or CCM *********************************/

  if (h->Init.HeaderWidthUnit == _HEADERWIDTHUNIT_WORD)
  {
    size_in_bytes = h->Init.HeaderSize * 4U;
  }
  else
  {
    size_in_bytes = h->Init.HeaderSize;
  }

  if (size_in_bytes != 0U)
  {

#if defined()

    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    if ((size_in_bytes % 16U) == 0U)
    {
      /* HeaderSize %4, no padding */
      for (loopcounter = 0U; (loopcounter < (size_in_bytes / 4U)); loopcounter += 4U)
      {
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        /* Wait for IFEM to be raised */
        if (_WaitOnIFEMFlag(h, Timeout) != HAL_OK)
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
    else
    {
      /*Write header block in the IN FIFO without last block */
      for (loopcounter = 0U; (loopcounter < ((size_in_bytes / 16U) * 4U)); loopcounter += 4U)
      {
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        /* Wait for IFEM to be raised */
        if (_WaitOnIFEMFlag(h, Timeout) != HAL_OK)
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
      /*  Last block optionally pad the data with zeros*/
      for (loopcounter = 0U; (loopcounter < ((size_in_bytes / 4U) % 4U)); loopcounter++)
      {
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
      }
      /* If the header size is a multiple of words */
      if ((size_in_bytes % 4U) == 0U)
      {
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DIN = 0x0U;
          loopcounter++;
        }
      }
      else
      {
        /* Enter last bytes, padded with zeroes */
        tmp =  *(uint32_t *)(h->Init.Header + h->HeaderCount);
        tmp &= mask[(((h->Init.DataType) >> 5) * 2U) + (size_in_bytes % 4U)];
        h->Instance->DIN = tmp;
        loopcounter++;
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DIN = 0x0U;
          loopcounter++;
        }
      }
      /* Wait for CCF IFEM to be raised */
      if (_WaitOnIFEMFlag(h, Timeout) != HAL_OK)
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
    /* Wait until the complete message has been processed */
    if (_WaitOnBUSYFlag(h, Timeout) != HAL_OK)
    {
      /* Disable the  peripheral clock */
      __HAL__DISABLE(h);

      /* Change state */
      h->ErrorCode |= HAL__ERROR_TIMEOUT;
      h->State = HAL__STATE_READY;

      /* Process unlocked & return error */
      __HAL_UNLOCK(h);
      return HAL_ERROR;
    }

#else /*  */

    if (h->Init.Algorithm == __GCM_GMAC)
    {
      /* Workaround 1 :only  before re-enabling the IP, datatype can be configured.*/
      MODIFY_REG(h->Instance->CR, _CR_DATATYPE, h->Init.DataType);

      /* Select header phase */
      _SET_PHASE(h, _PHASE_HEADER);

      /* Enable the  peripheral */
      __HAL__ENABLE(h);

    }
    /* If size_in_bytes is a multiple of blocks (a multiple of four 32-bits words ) */
    if ((size_in_bytes % 16U) == 0U)
    {
      /* No padding */
      for (loopcounter = 0U; (loopcounter < (size_in_bytes / 4U)); loopcounter += 4U)
      {
        /* Write the input block in the data input register */
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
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
        /* Clear CCF flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
      }
    }
    else
    {
      /*Write header block in the IN FIFO without last block */
      for (loopcounter = 0U; (loopcounter < ((size_in_bytes / 16U) * 4U)); loopcounter += 4U)
      {
        /* Write the input block in the data input register */
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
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
        /* Clear CCF flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
      }
      /* Write last complete words */
      for (loopcounter = 0U; (loopcounter < ((size_in_bytes / 4U) % 4U)); loopcounter++)
      {
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
      }
      /* If the header size is a multiple of words */
      if ((size_in_bytes % 4U) == 0U)
      {
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DINR = 0x0U;
          loopcounter++;
        }
      }
      else
      {
        /* Enter last bytes, padded with zeroes */
        tmp =  *(uint32_t *)(h->Init.Header + h->HeaderCount);
        tmp &= mask[(h->Init.DataType * 2U) + (size_in_bytes % 4U)];
        h->Instance->DINR = tmp;
        loopcounter++;
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DINR = 0x0U;
          loopcounter++;
        }
      }

      if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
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
      /* Clear CCF flag */
      __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
    }
#endif /* End  or  */
  }
  else
  {
#if defined()
    if (h->Init.Algorithm == __GCM_GMAC)
    {
      /*Workaround 1: only , before re-enabling the IP, datatype can be configured.*/
      MODIFY_REG(h->Instance->CR, _CR_DATATYPE, h->Init.DataType);

      /* Select header phase */
      _SET_PHASE(h, _PHASE_HEADER);

      /* Enable the  peripheral */
      __HAL__ENABLE(h);
    }
#endif /*  */
  }
  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Sets the header phase when using DMA in process
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module(Header & HeaderSize)
  * @retval None
  */
static HAL_StatusTypeDef _GCMCCM_SetHeaderPhase_DMA(_HandleTypeDef *h)
{
  __IO uint32_t count  = 0U;
  uint32_t loopcounter;
  uint32_t headersize_in_bytes;
  uint32_t tmp;
  uint32_t mask[12] = {0x0U, 0xFF000000U, 0xFFFF0000U, 0xFFFFFF00U,  /* 32-bit data type */
                       0x0U, 0x0000FF00U, 0x0000FFFFU, 0xFF00FFFFU,  /* 16-bit data type */
                       0x0U, 0x000000FFU, 0x0000FFFFU, 0x00FFFFFFU
                      }; /*  8-bit data type */

  /***************************** Header phase for GCM/GMAC or CCM *********************************/
  if (h->Init.HeaderWidthUnit == _HEADERWIDTHUNIT_WORD)
  {
    headersize_in_bytes = h->Init.HeaderSize * 4U;
  }
  else
  {
    headersize_in_bytes = h->Init.HeaderSize;
  }

  if (headersize_in_bytes != 0U)
  {

#if defined()

    /* Select header phase */
    _SET_PHASE(h, _PHASE_HEADER);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);

    if ((headersize_in_bytes % 16U) == 0U)
    {
      /* HeaderSize %4, no padding */
      for (loopcounter = 0U; (loopcounter < (headersize_in_bytes / 4U)); loopcounter += 4U)
      {
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        /* Wait for IFEM to be raised */
        count = _TIMEOUT_GCMCCMHEADERPHASE;
        do
        {
          count-- ;
          if (count == 0U)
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
        } while (HAL_IS_BIT_CLR(h->Instance->SR, _FLAG_IFEM));
      }
    }
    else
    {
      /*Write header block in the IN FIFO without last block */
      for (loopcounter = 0U; (loopcounter < ((headersize_in_bytes / 16U) * 4U)); loopcounter += 4U)
      {
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        /* Wait for IFEM to be raised */
        count = _TIMEOUT_GCMCCMHEADERPHASE;
        do
        {
          count-- ;
          if (count == 0U)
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
        } while (HAL_IS_BIT_CLR(h->Instance->SR, _FLAG_IFEM));
      }
      /*  Last block optionally pad the data with zeros*/
      for (loopcounter = 0U; (loopcounter < ((headersize_in_bytes / 4U) % 4U)); loopcounter++)
      {
        h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
      }
      /* If the header size is a multiple of words */
      if ((headersize_in_bytes % 4U) == 0U)
      {
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DIN = 0x0U;
          loopcounter++;
        }
      }
      else
      {
        /* Enter last bytes, padded with zeroes */
        tmp =  *(uint32_t *)(h->Init.Header + h->HeaderCount);
        tmp &= mask[(((h->Init.DataType) >> 5) * 2U) + (headersize_in_bytes % 4U)];
        h->Instance->DIN = tmp;
        loopcounter++;
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DIN = 0x0U;
          loopcounter++;
        }
      }
      /* Wait for IFEM to be raised */
      count = _TIMEOUT_GCMCCMHEADERPHASE;
      do
      {
        count-- ;
        if (count == 0U)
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
      } while (HAL_IS_BIT_CLR(h->Instance->SR, _FLAG_IFEM));
    }
    /* Wait until the complete message has been processed */
    count = _TIMEOUT_GCMCCMHEADERPHASE;
    do
    {
      count-- ;
      if (count == 0U)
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
    } while (HAL_IS_BIT_SET(h->Instance->SR, _FLAG_BUSY));

#else /*  */

    if (h->Init.Algorithm == __GCM_GMAC)
    {
      /* Workaround 1: only , before re-enabling the IP, datatype can be configured.*/
      MODIFY_REG(h->Instance->CR, _CR_DATATYPE, h->Init.DataType);

      /* Select header phase */
      _SET_PHASE(h, _PHASE_HEADER);

      /* Enable the  peripheral */
      __HAL__ENABLE(h);
    }
    if ((headersize_in_bytes % 16U) == 0U)
    {
      /* HeaderSize %4, no padding */
      for (loopcounter = 0U; (loopcounter < (headersize_in_bytes / 4U)); loopcounter += 4U)
      {
        /* Write the input block in the data input register */
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        /*Wait on CCF flag*/
        count = _TIMEOUT_GCMCCMHEADERPHASE;
        do
        {
          count-- ;
          if (count == 0U)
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
        } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));

        /* Clear CCF flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
      }
    }
    else
    {
      /*Write header block in the IN FIFO without last block */
      for (loopcounter = 0U; (loopcounter < ((headersize_in_bytes / 16U) * 4U)); loopcounter += 4U)
      {
        /* Write the Input block in the Data Input register */
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;

        /*Wait on CCF flag*/
        count = _TIMEOUT_GCMCCMHEADERPHASE;
        do
        {
          count-- ;
          if (count == 0U)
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
        } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));

        /* Clear CCF flag */
        __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
      }
      /*  Last block optionally pad the data with zeros*/
      for (loopcounter = 0U; (loopcounter < ((headersize_in_bytes / 4U) % 4U)); loopcounter++)
      {
        h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
        h->HeaderCount++ ;
      }
      /* If the header size is a multiple of words */
      if ((headersize_in_bytes % 4U) == 0U)
      {
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DINR = 0x0U;
          loopcounter++;
        }
      }
      else
      {
        /* Enter last bytes, padded with zeroes */
        tmp =  *(uint32_t *)(h->Init.Header + h->HeaderCount);
        tmp &= mask[(h->Init.DataType * 2U) + (headersize_in_bytes % 4U)];
        h->Instance->DINR = tmp;
        loopcounter++;
        /* Pad the data with zeros to have a complete block */
        while (loopcounter < 4U)
        {
          h->Instance->DINR = 0x0U;
          loopcounter++;
        }
      }
      /*Wait on CCF flag*/
      count = _TIMEOUT_GCMCCMHEADERPHASE;
      do
      {
        count-- ;
        if (count == 0U)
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
      } while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF));

      /* Clear CCF flag */
      __HAL__CLEAR_FLAG(h, _CCF_CLEAR);
    }
#endif /* End  or   */
  }
  else
  {
#if defined()
    if (h->Init.Algorithm == __GCM_GMAC)
    {
      /*Workaround 1: only , before re-enabling the IP, datatype can be configured.*/
      MODIFY_REG(h->Instance->CR, _CR_DATATYPE, h->Init.DataType);

      /* Select header phase */
      _SET_PHASE(h, _PHASE_HEADER);

      /* Enable the  peripheral */
      __HAL__ENABLE(h);
    }
#endif /*  */
  }
  /* Return function status */
  return HAL_OK;
}

/**
  * @brief  Sets the header phase in interrupt mode
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module(Header & HeaderSize)
  * @retval None
  */
static void _GCMCCM_SetHeaderPhase_IT(_HandleTypeDef *h)
{
  uint32_t loopcounter;
  uint32_t headersize_in_bytes;
#if defined()
  uint32_t lastwordsize;
  uint32_t npblb;
#endif /*  */
  uint32_t tmp;
  uint32_t mask[12] = {0x0U, 0xFF000000U, 0xFFFF0000U, 0xFFFFFF00U,  /* 32-bit data type */
                       0x0U, 0x0000FF00U, 0x0000FFFFU, 0xFF00FFFFU,  /* 16-bit data type */
                       0x0U, 0x000000FFU, 0x0000FFFFU, 0x00FFFFFFU
                      }; /*  8-bit data type */

  if (h->Init.HeaderWidthUnit == _HEADERWIDTHUNIT_WORD)
  {
    headersize_in_bytes = h->Init.HeaderSize * 4U;
  }
  else
  {
    headersize_in_bytes = h->Init.HeaderSize;
  }

  /***************************** Header phase *********************************/

#if defined()
  if (headersize_in_bytes <= ((uint32_t)(h->HeaderCount) * 4U))
  {
    /* Disable interrupts */
    __HAL__DISABLE_IT(h, _IT_INI);

    /* Disable the  peripheral */
    __HAL__DISABLE(h);

    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

    /* Select payload phase once the header phase is performed */
    _SET_PHASE(h, _PHASE_PAYLOAD);

    /* Enable Interrupts */
    __HAL__ENABLE_IT(h, _IT_INI | _IT_OUTI);

    /* Enable the  peripheral */
    __HAL__ENABLE(h);
  }
  else if (((headersize_in_bytes / 4U) - (h->HeaderCount)) >= 4U)

  {
    /* HeaderSize %4, no padding */
    h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++ ;
    h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++  ;
    h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++ ;
    h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++ ;
  }
  else
  {
    /*  Last block optionally pad the data with zeros*/
    for (loopcounter = 0U; loopcounter < ((headersize_in_bytes / 4U) % 4U); loopcounter++)
    {
      h->Instance->DIN = *(uint32_t *)(h->Init.Header + h->HeaderCount);
      h->HeaderCount++ ;
    }
    if ((headersize_in_bytes % 4U) == 0U)
    {
      /* Pad the data with zeros to have a complete block */
      while (loopcounter < 4U)
      {
        h->Instance->DIN = 0x0U;
        loopcounter++;
        h->HeaderCount++;
      }
    }
    else
    {
      /* Enter last bytes, padded with zeros */
      tmp =  *(uint32_t *)(h->Init.Header + h->HeaderCount);
      tmp &= mask[(((h->Init.DataType) >> 5) * 2U) + (headersize_in_bytes % 4U)];
      h->Instance->DIN = tmp;
      loopcounter++;
      h->HeaderCount++;
      /* Pad the data with zeros to have a complete block */
      while (loopcounter < 4U)
      {
        h->Instance->DIN = 0x0U;
        loopcounter++;
        h->HeaderCount++;
      }
    }
  }
#else /*  */

  if (headersize_in_bytes <= ((uint32_t)(h->HeaderCount) * 4U))
  {
    /* Set the phase */
    h->Phase = _PHASE_PROCESS;

    /*  Payload phase not supported in CCM 2  */
    if (h->Init.Algorithm == __GCM_GMAC)
    {
      /* Select payload phase once the header phase is performed */
      MODIFY_REG(h->Instance->CR, _CR_GCMPH, _PHASE_PAYLOAD);
    }
    if (h->Init.Algorithm == __CCM)
    {
      /* Increment HeaderCount to pass in _GCMCCM_SetPayloadPhase_IT */
      h->HeaderCount++;
    }
    /* Write the payload Input block in the IN FIFO */
    if (h->Size == 0U)
    {
      /* Disable interrupts */
      __HAL__DISABLE_IT(h, _IT_CCFIE | _IT_ERRIE);

      /* Change the  state */
      h->State = HAL__STATE_READY;

      /* Process unlocked */
      __HAL_UNLOCK(h);
    }
    else if (h->Size >= 16U)
    {
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
      h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;

      if ((h->InCount == (h->Size / 4U)) && ((h->Size % 16U) == 0U))
      {
        /* Call the input data transfer complete callback */
#if (USE_HAL__REGISTER_CALLBACKS == 1)
        /*Call registered Input complete callback*/
        h->InCpltCallback(h);
#else
        /*Call legacy weak Input complete callback*/
        HAL__InCpltCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
      }
    }
    else /* Size < 4 words  : first block is the last block*/
    {
      /* Workaround not implemented, Size should be %4  otherwise Tag will  be incorrectly
      generated for GCM Ention. Workaround is implemented in polling mode, so if last block of
      payload <128bit don't use _Ent_IT otherwise TAG is incorrectly generated for GCM Ention. */

      /* Compute the number of padding bytes in last block of payload */
      npblb = ((((uint32_t)(h->Size) / 16U) + 1U) * 16U) - (uint32_t)(h->Size);

      /* Number of valid words (lastwordsize) in last block */
      if ((npblb % 4U) == 0U)
      {
        lastwordsize = (16U - npblb) / 4U;
      }
      else
      {
        lastwordsize = ((16U - npblb) / 4U) + 1U;
      }

      /*  Last block optionally pad the data with zeros*/
      for (loopcounter = 0U; loopcounter < lastwordsize; loopcounter++)
      {
        h->Instance->DINR = *(uint32_t *)(h->pInBuffPtr + h->InCount);
        h->InCount++;
      }
      while (loopcounter < 4U)
      {
        /* Pad the data with zeros to have a complete block */
        h->Instance->DINR = 0x0U;
        loopcounter++;
      }
    }
  }
  else if (((headersize_in_bytes / 4U) - (h->HeaderCount)) >= 4U)
  {
    /* Write the input block in the IN FIFO */
    h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++;
    h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++;
    h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++;
    h->Instance->DINR  = *(uint32_t *)(h->Init.Header + h->HeaderCount);
    h->HeaderCount++;
  }
  else /*HeaderSize < 4 or HeaderSize >4 & HeaderSize %4 != 0*/
  {
    /*  Last block optionally pad the data with zeros*/
    for (loopcounter = 0U; loopcounter < ((headersize_in_bytes / 4U) % 4U); loopcounter++)
    {
      h->Instance->DINR = *(uint32_t *)(h->Init.Header + h->HeaderCount);
      h->HeaderCount++ ;
    }
    /* If the header size is a multiple of words */
    if ((headersize_in_bytes % 4U) == 0U)
    {
      /* Pad the data with zeros to have a complete block */
      while (loopcounter < 4U)
      {
        h->Instance->DINR = 0x0U;
        loopcounter++;
        h->HeaderCount++;
      }
    }
    else
    {
      /* Enter last bytes, padded with zeros */
      tmp =  *(uint32_t *)(h->Init.Header + h->HeaderCount);
      tmp &= mask[(h->Init.DataType * 2U) + (headersize_in_bytes % 4U)];
      h->Instance->DINR = tmp;
      loopcounter++;
      h->HeaderCount++;
      /* Pad the data with zeros to have a complete block */
      while (loopcounter < 4U)
      {
        h->Instance->DINR = 0x0U;
        loopcounter++;
        h->HeaderCount++;
      }
    }
  }
#endif /* End  or  */
}


/**
  * @brief  Workaround used for GCM/CCM mode.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module
  * @param  Timeout: specify Timeout value
  * @retval None
  */
static void _Workaround(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t lastwordsize;
  uint32_t npblb;
#if defined()
  uint32_t  iv1temp;
  uint32_t  temp[4] = {0};
  uint32_t  temp2[4] = {0};
#endif /*  */
  uint32_t intermediate_data[4] = {0};
  uint32_t index;

  /* Compute the number of padding bytes in last block of payload */
  npblb = ((((uint32_t)(h->Size) / 16U) + 1U) * 16U) - (uint32_t)(h->Size);

  /* Number of valid words (lastwordsize) in last block */
  if ((npblb % 4U) == 0U)
  {
    lastwordsize = (16U - npblb) / 4U;
  }
  else
  {
    lastwordsize = ((16U - npblb) / 4U) + 1U;
  }

#if defined()

  /* Workaround 2, case GCM ention */
  if (h->Init.Algorithm == __GCM)
  {
    if ((h->Instance->CR & _CR_ALGODIR) == _OPERATINGMODE_ENT)
    {
      /*Workaround in order to properly compute authentication tags while doing
       a GCM ention with the last block of payload size inferior to 128 bits*/
      /* Disable  to start the final phase */
      __HAL__DISABLE(h);

      /*Update _IV1R register and ALGOMODE*/
      h->Instance->IV1RR = ((h->Instance->CSGCMCCM7R) - 1U);
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, __CTR);

      /* Enable  to start the final phase */
      __HAL__ENABLE(h);
    }
    /*  Last block optionally pad the data with zeros*/
    for (index = 0; index < lastwordsize; index ++)
    {
      /* Write the last input block in the IN FIFO */
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
    }
    while (index < 4U)
    {
      /* Pad the data with zeros to have a complete block */
      h->Instance->DIN  = 0U;
      index++;
    }
    /* Wait for OFNE flag to be raised */
    if (_WaitOnOFNEFlag(h, Timeout) != HAL_OK)
    {
      /* Disable the  peripheral clock */
      __HAL__DISABLE(h);

      /* Change state */
      h->ErrorCode |= HAL__ERROR_TIMEOUT;
      h->State = HAL__STATE_READY;

      /* Process Unlocked */
      __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1)
      /*Call registered error callback*/
      h->ErrorCallback(h);
#else
      /*Call legacy weak error callback*/
      HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }
    if ((h->Instance->SR & _FLAG_OFNE) != 0x0U)
    {
      for (index = 0U; index < 4U; index++)
      {
        /* Read the output block from the output FIFO */
        intermediate_data[index] = h->Instance->DOUT;

        /* Intermediate data buffer to be used in for the workaround*/
        *(uint32_t *)(h->pOutBuffPtr + (h->OutCount)) = intermediate_data[index];
        h->OutCount++;
      }
    }

    if ((h->Instance->CR & _CR_ALGODIR) == _OPERATINGMODE_ENT)
    {
      /*workaround in order to properly compute authentication tags while doing
      a GCM ention with the last block of payload size inferior to 128 bits*/
      /* Change the  mode to GCM mode and Select Final phase */
      /* configured  CHMOD GCM   */
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, __GCM);

      /* configured  final phase  */
      MODIFY_REG(h->Instance->CR, _CR_GCM_CCMPH, _PHASE_FINAL);

      if ((h->Instance->CR & _CR_DATATYPE) == _DATATYPE_32B)
      {
        if ((npblb % 4U) == 1U)
        {
          intermediate_data[lastwordsize - 1U] &= 0xFFFFFF00U;
        }
        if ((npblb % 4U) == 2U)
        {
          intermediate_data[lastwordsize - 1U] &= 0xFFFF0000U;
        }
        if ((npblb % 4U) == 3U)
        {
          intermediate_data[lastwordsize - 1U] &= 0xFF000000U;
        }
      }
      else if ((h->Instance->CR & _CR_DATATYPE) == _DATATYPE_8B)
      {
        if ((npblb % 4U) == 1U)
        {
          intermediate_data[lastwordsize - 1U] &= __REV(0xFFFFFF00U);
        }
        if ((npblb % 4U) == 2U)
        {
          intermediate_data[lastwordsize - 1U] &= __REV(0xFFFF0000U);
        }
        if ((npblb % 4U) == 3U)
        {
          intermediate_data[lastwordsize - 1U] &= __REV(0xFF000000U);
        }
      }
      else if ((h->Instance->CR & _CR_DATATYPE) == _DATATYPE_16B)
      {
        if ((npblb % 4U) == 1U)
        {
          intermediate_data[lastwordsize - 1U] &= __ROR((0xFFFFFF00U), 16);
        }
        if ((npblb % 4U) == 2U)
        {
          intermediate_data[lastwordsize - 1U] &= __ROR((0xFFFF0000U), 16);
        }
        if ((npblb % 4U) == 3U)
        {
          intermediate_data[lastwordsize - 1U] &= __ROR((0xFF000000U), 16);
        }
      }
      else /*_DATATYPE_1B*/
      {
        if ((npblb % 4U) == 1U)
        {
          intermediate_data[lastwordsize - 1U] &= __RBIT(0xFFFFFF00U);
        }
        if ((npblb % 4U) == 2U)
        {
          intermediate_data[lastwordsize - 1U] &= __RBIT(0xFFFF0000U);
        }
        if ((npblb % 4U) == 3U)
        {
          intermediate_data[lastwordsize - 1U] &= __RBIT(0xFF000000U);
        }
      }
      for (index = 0U; index < lastwordsize; index ++)
      {
        /*Write the intermediate_data in the IN FIFO */
        h->Instance->DIN = intermediate_data[index];
      }
      while (index < 4U)
      {
        /* Pad the data with zeros to have a complete block */
        h->Instance->DIN  = 0x0U;
        index++;
      }
      /* Wait for OFNE flag to be raised */
      if (_WaitOnOFNEFlag(h, Timeout) != HAL_OK)
      {
        /* Disable the  peripheral clock */
        __HAL__DISABLE(h);

        /* Change state */
        h->ErrorCode |= HAL__ERROR_TIMEOUT;
        h->State = HAL__STATE_READY;

        /* Process unlocked */
        __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1)
        /*Call registered error callback*/
        h->ErrorCallback(h);
#else
        /*Call legacy weak error callback*/
        HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
      }

      if ((h->Instance->SR & _FLAG_OFNE) != 0x0U)
      {
        for (index = 0U; index < 4U; index++)
        {
          intermediate_data[index] = h->Instance->DOUT;
        }
      }
    }
  } /* End of GCM ention */
  else
  {
    /* Workaround 2, case CCM detion, in order to properly compute
      authentication tags while doing a CCM detion with the last block
      of payload size inferior to 128 bits*/

    if ((h->Instance->CR & _CR_ALGODIR) == _OPERATINGMODE_DET)
    {
      iv1temp = h->Instance->CSGCMCCM7R;

      /* Disable  to start the final phase */
      __HAL__DISABLE(h);

      temp[0] =  h->Instance->CSGCMCCM0R;
      temp[1] =  h->Instance->CSGCMCCM1R;
      temp[2] =  h->Instance->CSGCMCCM2R;
      temp[3] =  h->Instance->CSGCMCCM3R;

      h->Instance->IV1RR = iv1temp;

      /* Configured  CHMOD CTR   */
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, __CTR);

      /* Enable  to start the final phase */
      __HAL__ENABLE(h);
    }
    /*  Last block optionally pad the data with zeros*/
    for (index = 0; index < lastwordsize; index ++)
    {
      /* Write the last Input block in the IN FIFO */
      h->Instance->DIN  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
      h->InCount++;
    }
    while (index < 4U)
    {
      /* Pad the data with zeros to have a complete block */
      h->Instance->DIN  = 0U;
      index++;
    }
    /* Wait for OFNE flag to be raised */
    if (_WaitOnOFNEFlag(h, Timeout) != HAL_OK)
    {
      /* Disable the  peripheral clock */
      __HAL__DISABLE(h);

      /* Change state */
      h->ErrorCode |= HAL__ERROR_TIMEOUT;
      h->State = HAL__STATE_READY;

      /* Process Unlocked */
      __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1U)
      /*Call registered error callback*/
      h->ErrorCallback(h);
#else
      /*Call legacy weak error callback*/
      HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }

    if ((h->Instance->SR & _FLAG_OFNE) != 0x0U)
    {
      for (index = 0U; index < 4U; index++)
      {
        /* Read the Output block from the Output FIFO */
        intermediate_data[index] = h->Instance->DOUT;

        /*intermediate data buffer to be used in for the workaround*/
        *(uint32_t *)(h->pOutBuffPtr + (h->OutCount)) = intermediate_data[index];
        h->OutCount++;
      }
    }

    if ((h->Instance->CR & _CR_ALGODIR) == _OPERATINGMODE_DET)
    {
      temp2[0] =  h->Instance->CSGCMCCM0R;
      temp2[1] =  h->Instance->CSGCMCCM1R;
      temp2[2] =  h->Instance->CSGCMCCM2R;
      temp2[3] =  h->Instance->CSGCMCCM3R;

      /* configured  CHMOD CCM   */
      MODIFY_REG(h->Instance->CR, _CR_ALGOMODE, __CCM);

      /* configured  Header phase  */
      MODIFY_REG(h->Instance->CR, _CR_GCM_CCMPH, _PHASE_HEADER);

      /*set to zero the bits corresponding to the padded bits*/
      for (index = lastwordsize; index < 4U; index ++)
      {
        intermediate_data[index] = 0U;
      }
      if ((npblb % 4U) == 1U)
      {
        intermediate_data[lastwordsize - 1U] &= 0xFFFFFF00U;
      }
      if ((npblb % 4U) == 2U)
      {
        intermediate_data[lastwordsize - 1U] &= 0xFFFF0000U;
      }
      if ((npblb % 4U) == 3U)
      {
        intermediate_data[lastwordsize - 1U] &= 0xFF000000U;
      }
      for (index = 0U; index < 4U ; index ++)
      {
        intermediate_data[index] ^=  temp[index];
        intermediate_data[index] ^=  temp2[index];
      }
      for (index = 0U; index < 4U; index ++)
      {
        /* Write the last Input block in the IN FIFO */
        h->Instance->DIN  = intermediate_data[index] ;
      }

      /* Wait for BUSY flag to be raised */
      if (_WaitOnBUSYFlag(h, Timeout) != HAL_OK)
      {
        /* Disable the  peripheral clock */
        __HAL__DISABLE(h);

        /* Change state */
        h->ErrorCode |= HAL__ERROR_TIMEOUT;
        h->State = HAL__STATE_READY;

        /* Process Unlocked */
        __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1U)
        /*Call registered error callback*/
        h->ErrorCallback(h);
#else
        /*Call legacy weak error callback*/
        HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
      }
    }
  } /* End of CCM WKA*/

  /* Process Unlocked */
  __HAL_UNLOCK(h);

#else /*  */

  /*Workaround 2: case GCM ention, during payload phase and before inserting
  the last block of paylaod, which size is inferior to  128 bits  */

  if ((h->Instance->CR & _CR_MODE) == _OPERATINGMODE_ENT)
  {
    /* configured  CHMOD CTR   */
    MODIFY_REG(h->Instance->CR, _CR_CHMOD, __CTR);
  }
  /*  last block optionally pad the data with zeros*/
  for (index = 0U; index < lastwordsize; index ++)
  {
    /* Write the last Input block in the IN FIFO */
    h->Instance->DINR  = *(uint32_t *)(h->pInBuffPtr + h->InCount);
    h->InCount++;
  }
  while (index < 4U)
  {
    /* pad the data with zeros to have a complete block */
    h->Instance->DINR  = 0U;
    index++;
  }
  /* Wait for CCF flag to be raised */
  if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
  {
    h->State = HAL__STATE_READY;
    __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1U)
    /*Call registered error callback*/
    h->ErrorCallback(h);
#else
    /*Call legacy weak error callback*/
    HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
  }

  /* Clear CCF Flag */
  __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

  for (index = 0U; index < 4U; index++)
  {
    /* Read the Output block from the Output FIFO */
    intermediate_data[index] = h->Instance->DOUTR;

    /*intermediate data buffer to be used in  the workaround*/
    *(uint32_t *)(h->pOutBuffPtr + (h->OutCount)) = intermediate_data[index];
    h->OutCount++;
  }

  if ((h->Instance->CR & _CR_MODE) == _OPERATINGMODE_ENT)
  {
    /* configured  CHMOD GCM   */
    MODIFY_REG(h->Instance->CR, _CR_CHMOD, __GCM_GMAC);

    /* Select final phase */
    MODIFY_REG(h->Instance->CR, _CR_GCMPH, _PHASE_FINAL);

    if ((h->Instance->CR & _CR_DATATYPE) == _DATATYPE_32B)
    {
      if ((npblb % 4U) == 1U)
      {
        intermediate_data[lastwordsize - 1U] &= 0xFFFFFF00U;
      }
      if ((npblb % 4U) == 2U)
      {
        intermediate_data[lastwordsize - 1U] &= 0xFFFF0000U;
      }
      if ((npblb % 4U) == 3U)
      {
        intermediate_data[lastwordsize - 1U] &= 0xFF000000U;
      }
    }
    else if ((h->Instance->CR & _CR_DATATYPE) == _DATATYPE_8B)
    {
      if ((npblb % 4U) == 1U)
      {
        intermediate_data[lastwordsize - 1U] &= __REV(0xFFFFFF00U);
      }
      if ((npblb % 4U) == 2U)
      {
        intermediate_data[lastwordsize - 1U] &= __REV(0xFFFF0000U);
      }
      if ((npblb % 4U) == 3U)
      {
        intermediate_data[lastwordsize - 1U] &= __REV(0xFF000000U);
      }
    }
    else if ((h->Instance->CR & _CR_DATATYPE) == _DATATYPE_16B)
    {
      if ((npblb % 4U) == 1U)
      {
        intermediate_data[lastwordsize - 1U] &= __ROR((0xFFFFFF00U), 16);
      }
      if ((npblb % 4U) == 2U)
      {
        intermediate_data[lastwordsize - 1U] &= __ROR((0xFFFF0000U), 16);
      }
      if ((npblb % 4U) == 3U)
      {
        intermediate_data[lastwordsize - 1U] &= __ROR((0xFF000000U), 16);
      }
    }
    else /*_DATATYPE_1B*/
    {
      if ((npblb % 4U) == 1U)
      {
        intermediate_data[lastwordsize - 1U] &= __RBIT(0xFFFFFF00U);
      }
      if ((npblb % 4U) == 2U)
      {
        intermediate_data[lastwordsize - 1U] &= __RBIT(0xFFFF0000U);
      }
      if ((npblb % 4U) == 3U)
      {
        intermediate_data[lastwordsize - 1U] &= __RBIT(0xFF000000U);
      }
    }

    /*Write the intermediate_data in the IN FIFO */
    for (index = 0U; index < lastwordsize; index ++)
    {
      h->Instance->DINR  = intermediate_data[index];
    }
    while (index < 4U)
    {
      /* pad the data with zeros to have a complete block */
      h->Instance->DINR = 0U;
      index++;
    }
    /* Wait for CCF flag to be raised */
    if (_WaitOnCCFlag(h, Timeout) != HAL_OK)
    {
      /* Disable the  peripheral clock */
      __HAL__DISABLE(h);

      /* Change state */
      h->ErrorCode |= HAL__ERROR_TIMEOUT;
      h->State = HAL__STATE_READY;

      /* Process Unlocked */
      __HAL_UNLOCK(h);
#if (USE_HAL__REGISTER_CALLBACKS == 1U)
      /*Call registered error callback*/
      h->ErrorCallback(h);
#else
      /*Call legacy weak error callback*/
      HAL__ErrorCallback(h);
#endif /* USE_HAL__REGISTER_CALLBACKS */
    }
    /* Clear CCF Flag */
    __HAL__CLEAR_FLAG(h, _CCF_CLEAR);

    for (index = 0U; index < 4U; index++)
    {
      intermediate_data[index] = h->Instance->DOUTR;
    }
  }/*End of Workaround 2*/
#endif /* End  or  */
}
#endif /*  or GCM CCM defined*/
#if defined ()
#if defined (_CR_ALGOMODE__GCM)
/**
  * @brief  Handle  hardware block Timeout when waiting for IFEM flag to be raised.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @param  Timeout: Timeout duration.
  * @retval HAL status
  */
static HAL_StatusTypeDef _WaitOnIFEMFlag(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t tickstart;

  /* Get timeout */
  tickstart = HAL_GetTick();

  while (HAL_IS_BIT_CLR(h->Instance->SR, _FLAG_IFEM))
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
      {
        return HAL_ERROR;
      }
    }
  }
  return HAL_OK;
}
#endif /* GCM CCM defined*/
/**
  * @brief  Handle  hardware block Timeout when waiting for BUSY flag to be raised.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @param  Timeout: Timeout duration.
  * @retval HAL status
  */
static HAL_StatusTypeDef _WaitOnBUSYFlag(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t tickstart;

  /* Get timeout */
  tickstart = HAL_GetTick();

  while (HAL_IS_BIT_SET(h->Instance->SR, _FLAG_BUSY))
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
      {
        return HAL_ERROR;
      }
    }
  }
  return HAL_OK;
}


/**
  * @brief  Handle  hardware block Timeout when waiting for OFNE flag to be raised.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @param  Timeout: Timeout duration.
  * @retval HAL status
  */
static HAL_StatusTypeDef _WaitOnOFNEFlag(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t tickstart;

  /* Get timeout */
  tickstart = HAL_GetTick();

  while (HAL_IS_BIT_CLR(h->Instance->SR, _FLAG_OFNE))
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
      {
        return HAL_ERROR;
      }
    }
  }
  return HAL_OK;
}

#else /*  */

/**
  * @brief  Handle  hardware block Timeout when waiting for CCF flag to be raised.
  * @param  h: pointer to a _HandleTypeDef structure that contains
  *         the configuration information for  module.
  * @param  Timeout: Timeout duration.
  * @retval HAL status
  */
static HAL_StatusTypeDef _WaitOnCCFlag(_HandleTypeDef *h, uint32_t Timeout)
{
  uint32_t tickstart;

  /* Get timeout */
  tickstart = HAL_GetTick();

  while (HAL_IS_BIT_CLR(h->Instance->SR, _SR_CCF))
  {
    /* Check for the Timeout */
    if (Timeout != HAL_MAX_DELAY)
    {
      if (((HAL_GetTick() - tickstart) > Timeout) || (Timeout == 0U))
      {
        return HAL_ERROR;
      }
    }
  }
  return HAL_OK;
}

#endif /* End  or   */


/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL__MODULE_ENABLED */


/**
  * @}
  */
#endif /* Tiny or */
/**
  * @}
  */

