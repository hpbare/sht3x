#ifndef SHT3X_ESP_H_
#define SHT3X_ESP_H_

#include "sht3x.h"
#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SHT3X_ESP_DEFAULT_TIMEOUT_MS 1000

/** @brief ESP-IDF I2C context for SHT3x. */
typedef struct {
    i2c_master_dev_handle_t i2c_dev_handle;  /**< I2C master device handle. */
    int                     xfer_timeout_ms; /**< Transfer timeout in ms (0 = default, -1 = forever). */
} SHT3x_ESP_Context;

/** @brief Initialize SHT3x handle with ESP-IDF HAL callbacks (ctx must outlive the handle). */
SHT3x_Handle SHT3x_ESP_Init(const SHT3x_Config *config, SHT3x_ESP_Context *ctx);

#define SHT3x_ESP_Destroy                  SHT3x_Destroy
#define SHT3x_ESP_SetMode                  SHT3x_SetMode
#define SHT3x_ESP_SetI2cAddress            SHT3x_SetI2cAddress
#define SHT3x_ESP_GetI2cAddress            SHT3x_GetI2cAddress
#define SHT3x_ESP_SetRepeatability         SHT3x_SetRepeatability
#define SHT3x_ESP_SetMps                   SHT3x_SetMps
#define SHT3x_ESP_EnableArt                SHT3x_EnableArt
#define SHT3x_ESP_EnableClockStretch       SHT3x_EnableClockStretch
#define SHT3x_ESP_GetUserContext           SHT3x_GetUserContext
#define SHT3x_ESP_StartPeriodicMeasurement SHT3x_StartPeriodicMeasurement
#define SHT3x_ESP_StopPeriodicMeasurement  SHT3x_StopPeriodicMeasurement
#define SHT3x_ESP_ReadMeasurement          SHT3x_ReadMeasurement
#define SHT3x_ESP_HeaterEnable             SHT3x_HeaterEnable
#define SHT3x_ESP_SoftReset                SHT3x_SoftReset
#define SHT3x_ESP_ReadStatusRegister       SHT3x_ReadStatusRegister
#define SHT3x_ESP_ClearStatusRegister      SHT3x_ClearStatusRegister

#ifdef __cplusplus
}
#endif

#endif /* SHT3X_ESP_H_ */
