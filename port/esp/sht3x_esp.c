/* ESP-IDF (driver/i2c_master.h) HAL callbacks for SHT3x v1 driver. */
#include "sht3x_esp.h"

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static i2c_master_dev_handle_t s_i2c_dev = NULL;

int SHT3x_ESP_I2CWrite(uint8_t addr, const uint8_t *data, size_t len) {
    (void)addr;
    if (s_i2c_dev == NULL) {
        return -1;
    }
    return (i2c_master_transmit(s_i2c_dev, data, len, SHT3X_ESP_TIMEOUT_MS) == ESP_OK) ? 0 : -1;
}

int SHT3x_ESP_I2CRead(uint8_t addr, uint8_t *data, size_t len) {
    (void)addr;
    if (s_i2c_dev == NULL) {
        return -1;
    }
    return (i2c_master_receive(s_i2c_dev, data, len, SHT3X_ESP_TIMEOUT_MS) == ESP_OK) ? 0 : -1;
}

void SHT3x_ESP_DelayMs(uint32_t ms) {
    if (ms > 0u) {
        vTaskDelay(pdMS_TO_TICKS(ms) + 1u);
    }
}

void SHT3x_ESP_Bind(SHT3x_Dev *dev, i2c_master_dev_handle_t i2c_dev) {
    if (dev == NULL) {
        return;
    }
    s_i2c_dev      = i2c_dev;
    dev->i2c_write = SHT3x_ESP_I2CWrite;
    dev->i2c_read  = SHT3x_ESP_I2CRead;
    dev->delay_ms  = SHT3x_ESP_DelayMs;
}
