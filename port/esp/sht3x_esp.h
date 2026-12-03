/* ESP-IDF (driver/i2c_master.h) HAL callbacks for SHT3x v1 driver. */
#pragma once

#include <stdint.h>
#include <stddef.h>
#include "driver/i2c_master.h"
#include "sht3x.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SHT3X_ESP_TIMEOUT_MS  100

/* Bind ESP-IDF HAL callbacks and i2c_dev handle to dev before calling SHT3x_Init(). */
void SHT3x_ESP_Bind(SHT3x_Dev *dev, i2c_master_dev_handle_t i2c_dev);

int  SHT3x_ESP_I2CWrite(uint8_t addr, const uint8_t *data, size_t len);
int  SHT3x_ESP_I2CRead(uint8_t addr, uint8_t *data, size_t len);
void SHT3x_ESP_DelayMs(uint32_t ms);

#ifdef __cplusplus
}
#endif
