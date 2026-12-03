#include "sht3x_esp.h"

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static SHT3x_ESP_Context s_ctx;

static int _sht3x_esp_i2c_write(uint8_t addr, const uint8_t *data, size_t len) {
    (void)addr;
    if (!s_ctx.i2c_dev_handle) {
        return -1;
    }
    int timeout_ms = (s_ctx.xfer_timeout_ms == 0) ? SHT3X_ESP_DEFAULT_TIMEOUT_MS : s_ctx.xfer_timeout_ms;
    return (i2c_master_transmit(s_ctx.i2c_dev_handle, data, len, timeout_ms) == ESP_OK) ? 0 : -1;
}

static int _sht3x_esp_i2c_read(uint8_t addr, uint8_t *data, size_t len) {
    (void)addr;
    if (!s_ctx.i2c_dev_handle) {
        return -1;
    }
    int timeout_ms = (s_ctx.xfer_timeout_ms == 0) ? SHT3X_ESP_DEFAULT_TIMEOUT_MS : s_ctx.xfer_timeout_ms;
    return (i2c_master_receive(s_ctx.i2c_dev_handle, data, len, timeout_ms) == ESP_OK) ? 0 : -1;
}

static void _sht3x_esp_delay_ms(uint32_t ms) {
    if (ms > 0u) {
        vTaskDelay(pdMS_TO_TICKS(ms) + 1u);
    }
}

SHT3x_Status SHT3x_ESP_Init(SHT3x_Dev *dev, const SHT3x_ESP_Context *ctx) {
    if (!dev || !ctx || !ctx->i2c_dev_handle) {
        return SHT3X_ERR_PARAM;
    }

    s_ctx          = *ctx;
    dev->i2c_write = _sht3x_esp_i2c_write;
    dev->i2c_read  = _sht3x_esp_i2c_read;
    dev->delay_ms  = _sht3x_esp_delay_ms;

    return SHT3x_Init(dev);
}
