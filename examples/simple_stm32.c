/* Example: Using SHT3x v2.1.0 STM32 HAL port (STM32CubeMX + CMake). */
#include <stdio.h>
#include "main.h"
#include "sht3x_stm.h"

/* Provided by STM32CubeMX (e.g., Core/Inc/i2c.h) */
extern I2C_HandleTypeDef hi2c1;

#define I2C_TIMEOUT_MS 100u

void sht3x_example_run(void) {
    SHT3x_STM_Context stm_ctx = {
        .i2c_handle      = &hi2c1,
        .xfer_timeout_ms = I2C_TIMEOUT_MS,
    };

    SHT3x_Config cfg = {
        .mode                 = SHT3X_MODE_SINGLE_SHOT,
        .address              = SHT3X_I2C_ADDR_VSS,
        .repeatability        = SHT3X_REPEAT_HIGH,
        .mps                  = SHT3X_MPS_1,
        .enable_art           = false,
        .enable_clock_stretch = false,
    };

    SHT3x_Handle dev = SHT3x_STM_Init(&cfg, &stm_ctx);
    if (!dev) {
        printf("SHT3x_STM_Init failed.\n");
        return;
    }

    /* 1. Single-shot readings */
    for (int i = 0; i < 3; i++) {
        SHT3x_MeasurementData data;
        if (SHT3x_STM_ReadMeasurement(dev, &data) == SHT3X_OK) {
            printf("[Single-shot %d] T = %.2f C, RH = %.2f %%RH.\n", i, data.temperature_c, data.humidity_rh);
        }
        HAL_Delay(1000);
    }

    /* 2. Periodic mode */
    SHT3x_STM_SetMode(dev, SHT3X_MODE_PERIODIC);
    if (SHT3x_STM_StartPeriodicMeasurement(dev) == SHT3X_OK) {
        for (int i = 0; i < 3; i++) {
            HAL_Delay(1000);
            SHT3x_MeasurementData data;
            if (SHT3x_STM_ReadMeasurement(dev, &data) == SHT3X_OK) {
                printf("[Periodic %d] T = %.2f C, RH = %.2f %%RH.\n", i, data.temperature_c, data.humidity_rh);
            }
        }
        SHT3x_STM_StopPeriodicMeasurement(dev);
    }

    /* 3. Read status register */
    SHT3x_StatusRegister status = SHT3x_STM_ReadStatusRegister(dev);
    printf("Status: 0x%04X (heater=%u, alert=%u).\n", status.byte, status.bits.heater_status, status.bits.alert_pending_status);

    SHT3x_STM_Destroy(dev);
}
