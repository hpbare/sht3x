#ifndef SHT3X_STM_H_
#define SHT3X_STM_H_

#include "sht3x.h"

#ifdef __has_include
#if __has_include("stm32f4xx_hal.h")
#include "stm32f4xx_hal.h"
#elif __has_include("stm32f1xx_hal.h")
#include "stm32f1xx_hal.h"
#elif __has_include("stm32f0xx_hal.h")
#include "stm32f0xx_hal.h"
#elif __has_include("stm32f3xx_hal.h")
#include "stm32f3xx_hal.h"
#elif __has_include("stm32f7xx_hal.h")
#include "stm32f7xx_hal.h"
#elif __has_include("stm32g0xx_hal.h")
#include "stm32g0xx_hal.h"
#elif __has_include("stm32g4xx_hal.h")
#include "stm32g4xx_hal.h"
#elif __has_include("stm32h7xx_hal.h")
#include "stm32h7xx_hal.h"
#elif __has_include("stm32l4xx_hal.h")
#include "stm32l4xx_hal.h"
#else
#include "main.h"
#endif
#else /* __has_include */
#include "main.h"
#endif /* __has_include */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define SHT3X_STM_DEFAULT_TIMEOUT_MS 1000u

/** @brief STM32 HAL I2C context for SHT3x. */
typedef struct {
	I2C_HandleTypeDef *i2c_handle;     /**< STM32 HAL I2C master handle. */
    uint32_t	  	  xfer_timeout_ms; /**< Transfer timeout in ms (0 = default). */
} SHT3x_STM_Context;

/** @brief Initialize SHT3x handle with STM32 HAL callbacks (ctx must outlive the handle). */
SHT3x_Handle SHT3x_STM_Init(const SHT3x_Config *config, SHT3x_STM_Context *ctx);

#define SHT3x_STM_Destroy                  SHT3x_Destroy
#define SHT3x_STM_SetMode                  SHT3x_SetMode
#define SHT3x_STM_SetI2cAddress            SHT3x_SetI2cAddress
#define SHT3x_STM_GetI2cAddress            SHT3x_GetI2cAddress
#define SHT3x_STM_SetRepeatability         SHT3x_SetRepeatability
#define SHT3x_STM_SetMps                   SHT3x_SetMps
#define SHT3x_STM_EnableArt                SHT3x_EnableArt
#define SHT3x_STM_EnableClockStretch       SHT3x_EnableClockStretch
#define SHT3x_STM_GetUserContext           SHT3x_GetUserContext
#define SHT3x_STM_StartPeriodicMeasurement SHT3x_StartPeriodicMeasurement
#define SHT3x_STM_StopPeriodicMeasurement  SHT3x_StopPeriodicMeasurement
#define SHT3x_STM_ReadMeasurement          SHT3x_ReadMeasurement
#define SHT3x_STM_HeaterEnable             SHT3x_HeaterEnable
#define SHT3x_STM_SoftReset                SHT3x_SoftReset
#define SHT3x_STM_ReadStatusRegister       SHT3x_ReadStatusRegister
#define SHT3x_STM_ClearStatusRegister      SHT3x_ClearStatusRegister

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SHT3X_STM_H_ */
