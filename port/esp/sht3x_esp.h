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

/** @brief Bind ESP-IDF HAL callbacks and initialize the SHT3x device. */
SHT3x_Status SHT3x_ESP_Init(SHT3x_Dev *dev, const SHT3x_ESP_Context *ctx);

#define SHT3x_ESP_Read         SHT3x_Read
#define SHT3x_ESP_Deinit       SHT3x_Deinit
#define SHT3x_ESP_HeaterEnable SHT3x_HeaterEnable
#define SHT3x_ESP_ReadStatus   SHT3x_ReadStatus
#define SHT3x_ESP_ClearStatus  SHT3x_ClearStatus

#ifdef __cplusplus
}
#endif

#endif /* SHT3X_ESP_H_ */
