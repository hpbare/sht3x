#include "sht3x_esp.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static int _sht3x_esp_i2c_write(SHT3x_Handle s, const uint8_t *data, size_t len) {
    SHT3x_ESP_Context *ctx = (SHT3x_ESP_Context *)SHT3x_GetUserContext(s);
    if (!ctx || !ctx->i2c_dev_handle) {
        return -1;
    }
    int timeout_ms = (ctx->xfer_timeout_ms == 0) ? SHT3X_ESP_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    return (i2c_master_transmit(ctx->i2c_dev_handle, data, len, timeout_ms) == ESP_OK) ? 0 : -1;
}

static int _sht3x_esp_i2c_read(SHT3x_Handle s, uint8_t *data, size_t len) {
    SHT3x_ESP_Context *ctx = (SHT3x_ESP_Context *)SHT3x_GetUserContext(s);
    if (!ctx || !ctx->i2c_dev_handle) {
        return -1;
    }
    int timeout_ms = (ctx->xfer_timeout_ms == 0) ? SHT3X_ESP_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    return (i2c_master_receive(ctx->i2c_dev_handle, data, len, timeout_ms) == ESP_OK) ? 0 : -1;
}

static void _sht3x_esp_delay_ms(uint32_t ms) {
    if (ms > 0) {
        vTaskDelay(pdMS_TO_TICKS(ms) + 1u);
    }
}

SHT3x_Handle SHT3x_ESP_Init(const SHT3x_Config *config, SHT3x_ESP_Context *ctx) {
    if (!config || !ctx || !ctx->i2c_dev_handle) {
        return NULL;
    }

    if (ctx->address == 0) {
        ctx->address = config->address;
    }

    SHT3x_Config core_cfg = *config;
    core_cfg.i2c_read  = _sht3x_esp_i2c_read;
    core_cfg.i2c_write = _sht3x_esp_i2c_write;
    core_cfg.delay_ms  = _sht3x_esp_delay_ms;
    core_cfg.user_ctx  = ctx;

    return SHT3x_Init(&core_cfg);
}
