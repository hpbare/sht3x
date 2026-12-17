#ifndef SHT3X_TYPES_H_
#define SHT3X_TYPES_H_

#include <stdint.h>
#include <stddef.h>

typedef struct SHT3x_PrivateHandle* SHT3x_Handle;

/** @brief SHT3x status codes. */
typedef enum {
    SHT3X_OK                =  0,  /**< Operation completed successfully. */
    SHT3X_ERROR_INVALID_ARG = -1,  /**< Invalid argument. */
    SHT3X_ERROR_CRC         = -2,  /**< CRC-8 validation failed. */
    SHT3X_ERROR_I2C         = -3,  /**< I2C bus communication error. */
    SHT3X_ERROR_NOT_INIT    = -4,  /**< Driver not initialized. */
    SHT3X_ERROR_NO_MEM      = -5   /**< Memory allocation failed. */
} SHT3x_Status;

/** @brief 7-bit I2C device addresses. */
typedef enum {
    SHT3X_I2C_ADDR_VSS = 0x44u, /**< ADDR pin connected to VSS (default). */
    SHT3X_I2C_ADDR_VDD = 0x45u, /**< ADDR pin connected to VDD. */
    SHT3X_I2C_ADDR_NONE= 0x00u  /**< Invalid I2C address. */
} SHT3x_I2cAddress;

/** @brief Sensor operating mode. */
typedef enum {
    SHT3X_MODE_SINGLE_SHOT = 0, /**< Single measurement mode. */
    SHT3X_MODE_PERIODIC    = 1  /**< Periodic measurement mode. */
} SHT3x_MeasurementMode;

/** @brief Measurement repeatability level. */
typedef enum {
    SHT3X_REPEAT_LOW    = 0, /**< Low repeatability. */
    SHT3X_REPEAT_MEDIUM = 1, /**< Medium repeatability. */
    SHT3X_REPEAT_HIGH   = 2  /**< High repeatability. */
} SHT3x_Repeatability;

/** @brief Periodic-mode measurement rate (measurements per second). */
typedef enum {
    SHT3X_MPS_05 = 0, /**< 0.5 measurements per second. */
    SHT3X_MPS_1  = 1, /**< 1 measurement per second. */
    SHT3X_MPS_2  = 2, /**< 2 measurements per second. */
    SHT3X_MPS_4  = 3, /**< 4 measurements per second. */
    SHT3X_MPS_10 = 4  /**< 10 measurements per second. */
} SHT3x_MPS;

/** @brief 16-bit sensor status register. */
typedef union {
    struct {
        uint16_t write_data_checksum_status : 1; /**< 0: last write CRC OK, 1: failed. */
        uint16_t command_status             : 1; /**< 0: last command OK, 1: not processed. */
        uint16_t reserved_3_2               : 2; /**< Reserved. */
        uint16_t system_reset_detected      : 1; /**< 0: no reset, 1: reset detected. */
        uint16_t reserved_9_5               : 5; /**< Reserved. */
        uint16_t t_tracking_alert           : 1; /**< 0: no alert, 1: temperature alert. */
        uint16_t rh_tracking_alert          : 1; /**< 0: no alert, 1: humidity alert. */
        uint16_t reserved_12                : 1; /**< Reserved. */
        uint16_t heater_status              : 1; /**< 0: heater off, 1: heater on. */
        uint16_t reserved_14                : 1; /**< Reserved. */
        uint16_t alert_pending_status       : 1; /**< 0: no pending alert, 1: alert pending. */
    } bits;
    uint16_t byte;
} SHT3x_StatusRegister;

/** @brief Measurement result. */
typedef struct {
    float temperature_c; /**< Temperature in degrees Celsius. */
    float humidity_rh;   /**< Relative humidity in percent (%RH). */
} SHT3x_MeasurementData;

/** @brief Platform I2C write callback. Returns 0 on success. */
typedef int (*SHT3x_I2cWrite)(SHT3x_Handle s, const uint8_t *data, size_t len);

/** @brief Platform I2C read callback. Returns 0 on success. */
typedef int (*SHT3x_I2cRead)(SHT3x_Handle s, uint8_t *data, size_t len);

/** @brief Platform blocking delay callback, in milliseconds. */
typedef void (*SHT3x_DelayMs)(uint32_t ms);

#endif /* SHT3X_TYPES_H_ */