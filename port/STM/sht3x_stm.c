#include "sht3x_stm.h"

#ifdef __has_include
#if __has_include("FreeRTOS.h") && __has_include("task.h")
#include "FreeRTOS.h"
#include "task.h"
#define SHT3X_STM_USE_FREERTOS 1
#endif
#endif /* __has_include */

static int _sht3x_stm_i2c_write(SHT3x_Handle s, const uint8_t *data, size_t len) {
    SHT3x_STM_Context *ctx = (SHT3x_STM_Context *)SHT3x_GetUserContext(s);
    if (!ctx || !ctx->i2c_handle) {
        return -1;
    }
    uint32_t timeout_ms = (ctx->xfer_timeout_ms == 0) ? SHT3X_STM_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    uint16_t dev_addr   = (uint16_t)((uint16_t)SHT3x_STM_GetI2cAddress(s) << 1);
    return (HAL_I2C_Master_Transmit(ctx->i2c_handle, dev_addr, (uint8_t *)data, (uint16_t)len, timeout_ms) == HAL_OK) ? 0 : -1;
}

static int _sht3x_stm_i2c_read(SHT3x_Handle s, uint8_t *data, size_t len) {
    SHT3x_STM_Context *ctx = (SHT3x_STM_Context *)SHT3x_GetUserContext(s);
    if (!ctx || !ctx->i2c_handle) {
        return -1;
    }
    uint32_t timeout_ms = (ctx->xfer_timeout_ms == 0) ? SHT3X_STM_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    uint16_t dev_addr   = (uint16_t)((uint16_t)SHT3x_STM_GetI2cAddress(s) << 1);
    return (HAL_I2C_Master_Receive(ctx->i2c_handle, dev_addr, data, (uint16_t)len, timeout_ms) == HAL_OK) ? 0 : -1;
}

static void _sht3x_stm_delay_ms(uint32_t ms) {
    if (ms > 0) {
#if defined(SHT3X_STM_USE_FREERTOS)
        if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING) {
            vTaskDelay(pdMS_TO_TICKS(ms) + 1u);
            return;
        }
#endif
        HAL_Delay(ms);
    }
}

SHT3x_Handle SHT3x_STM_Init(const SHT3x_Config *config, SHT3x_STM_Context *ctx) {
    if (!config || !ctx || !ctx->i2c_handle) {
        return NULL;
    }

    SHT3x_Config core_cfg = *config;
    core_cfg.i2c_read  = _sht3x_stm_i2c_read;
    core_cfg.i2c_write = _sht3x_stm_i2c_write;
    core_cfg.delay_ms  = _sht3x_stm_delay_ms;
    core_cfg.user_ctx  = ctx;

    return SHT3x_Init(&core_cfg);
}
