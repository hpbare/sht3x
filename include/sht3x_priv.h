#ifndef SHT3X_PRIV_H_
#define SHT3X_PRIV_H_

#include "sht3x_types.h"

struct SHT3x_PrivateHandle {
    SHT3x_MeasurementMode mode;                    /**< Measurement mode. */
    SHT3x_I2cAddress      address;                 /**< 7-bit I2C address. */
    SHT3x_Repeatability   repeatability;           /**< Measurement repeatability level. */
    SHT3x_MPS             mps;                     /**< Measurements per second. */
    struct {
        uint8_t           enable_art:           1; /**< ART 4 Hz mode flag. */
        uint8_t           enable_clock_stretch: 1; /**< I2C clock-stretch flag. */
    } flags;
    SHT3x_I2cRead         i2c_read;                /**< Platform I2C read callback. */
    SHT3x_I2cWrite        i2c_write;               /**< Platform I2C write callback. */
    SHT3x_DelayMs         delay_ms;                /**< Platform millisecond delay callback. */
    void                  *user_ctx;               /**< Optional user context pointer. */
};

#endif /* SHT3X_PRIV_H_ */