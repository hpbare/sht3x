#ifndef SHT3X_H_
#define SHT3X_H_

#include "sht3x_types.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief SHT3x driver configuration. */
typedef struct {
    SHT3x_MeasurementMode mode;                  /**< Measurement mode. */
    SHT3x_I2cAddress      address;               /**< 7-bit I2C address. */
    SHT3x_Repeatability   repeatability;         /**< Measurement repeatability level */
    SHT3x_MPS             mps;                   /**< Measurements per second. */
    bool                  enable_art;            /**< Enable ART 4 Hz mode (periodic only) */
    bool                  enable_clock_stretch;  /**< Enable clock stretching (single-shot only) */
    SHT3x_I2cRead         i2c_read;              /**< Platform I2C read callback */
    SHT3x_I2cWrite        i2c_write;             /**< Platform I2C write callback */
    SHT3x_DelayMs         delay_ms;              /**< Platform millisecond delay callback */
    void                  *user_ctx;             /**< User context pointer */
} SHT3x_Config;

/**
 * @brief Allocate and initialize an SHT3x device handle.
 * @param[in] config Pointer to driver configuration struct.
 * @return Allocated SHT3x_Handle on success, or NULL if config is NULL or memory allocation fails.
 */
SHT3x_Handle SHT3x_Init(const SHT3x_Config *config);

/**
 * @brief Release memory allocated for an SHT3x device handle.
 * @param[in] s SHT3x handle.
 */
void SHT3x_Destroy(SHT3x_Handle s);

/** @brief Set measurement mode (single-shot or periodic). */
void SHT3x_SetMode(SHT3x_Handle s, SHT3x_MeasurementMode m);

/** @brief Set 7-bit I2C device address. */
void SHT3x_SetI2cAddress(SHT3x_Handle s, SHT3x_I2cAddress a);

/** @brief Get I2C address from handle. */
SHT3x_I2cAddress SHT3x_GetI2cAddress(SHT3x_Handle s);

/** @brief Set measurement repeatability level. */
void SHT3x_SetRepeatability(SHT3x_Handle s, SHT3x_Repeatability r);

/** @brief Set periodic measurement rate (measurements per second). */
void SHT3x_SetMps(SHT3x_Handle s, SHT3x_MPS mps);

/** @brief Enable or disable Accelerated Response Time (ART) in periodic mode. */
void SHT3x_EnableArt(SHT3x_Handle s, bool on_off);

/** @brief Enable or disable I2C clock stretching in single-shot mode. */
void SHT3x_EnableClockStretch(SHT3x_Handle s, bool on_off);

/** @brief Return the user context pointer stored in the handle. */
void *SHT3x_GetUserContext(SHT3x_Handle s);

/**
 * @brief Reset the sensor and start periodic measurement with the configured MPS and repeatability.
 * @param[in] s SHT3x handle.
 * @retval SHT3X_OK                Periodic measurement started.
 * @retval SHT3X_ERROR_INVALID_ARG Invalid handle, missing callbacks, or mode is not periodic.
 * @retval SHT3X_ERROR_I2C         I2C bus communication failed.
 */
SHT3x_Status SHT3x_StartPeriodicMeasurement(SHT3x_Handle s);

/**
 * @brief Stop periodic measurement and return the sensor to idle.
 * @param[in] s SHT3x handle.
 * @retval SHT3X_OK                Periodic measurement stopped.
 * @retval SHT3X_ERROR_INVALID_ARG s is NULL.
 * @retval SHT3X_ERROR_I2C         I2C bus communication failed.
 */
SHT3x_Status SHT3x_StopPeriodicMeasurement(SHT3x_Handle s);

/**
 * @brief Trigger (single-shot) or fetch (periodic) a temperature and humidity measurement.
 * @param[in] s Initialized device handle.
 * @param[out] d Pointer to struct to receive temperature (°C) and relative humidity (%RH).
 * @retval SHT3X_OK                Measurement read and CRC verified.
 * @retval SHT3X_ERROR_INVALID_ARG s or d is NULL, or mode is invalid.
 * @retval SHT3X_ERROR_I2C         I2C bus communication failed.
 * @retval SHT3X_ERROR_CRC         CRC-8 verification failed on received data.
 */
SHT3x_Status SHT3x_ReadMeasurement(SHT3x_Handle s, SHT3x_MeasurementData *d);

/**
 * @brief Enable or disable the on-chip heater.
 * @param[in] s Initialized device handle.
 * @param[in] on_off true to enable the heater, false to disable.
 * @retval SHT3X_OK                Heater state updated.
 * @retval SHT3X_ERROR_INVALID_ARG s is NULL.
 * @retval SHT3X_ERROR_I2C         I2C bus communication failed.
 */
SHT3x_Status SHT3x_HeaterEnable(SHT3x_Handle s, bool on_off);

/**
 * @brief Perform a soft reset of the sensor.
 * @param[in] s SHT3x handle.
 * @retval SHT3X_OK                Soft reset completed.
 * @retval SHT3X_ERROR_INVALID_ARG s is NULL.
 * @retval SHT3X_ERROR_I2C         I2C bus communication failed.
 */
SHT3x_Status SHT3x_SoftReset(SHT3x_Handle s);

/** @brief Read the 16-bit sensor status register (returns 0 on error). */
SHT3x_StatusRegister SHT3x_ReadStatusRegister(SHT3x_Handle s);

/** @brief Clear all alert and error flags in the sensor status register. */
SHT3x_Status SHT3x_ClearStatusRegister(SHT3x_Handle s);

#ifdef __cplusplus
}
#endif

#endif /* SHT3X_H_ */
