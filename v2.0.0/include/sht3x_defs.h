#ifndef SHT3X_DEFS_H_
#define SHT3X_DEFS_H_

/** @brief Raw-to-physical conversion macros. */
#define SHT3X_TEMP_C(raw)   (-45.0f + 175.0f * (float)(raw) / 65535.0f)
#define SHT3X_HUMID_RH(raw) (100.0f * (float)(raw) / 65535.0f)

/** @brief Periodic mode commands. */
typedef enum {
    SHT3X_CMD_START_PERIODIC_0_5_HIGH = 0x2032u, /**< 0.5 mps, high repeatability. */
    SHT3X_CMD_START_PERIODIC_0_5_MED  = 0x2024u, /**< 0.5 mps, medium repeatability. */
    SHT3X_CMD_START_PERIODIC_0_5_LOW  = 0x202Fu, /**< 0.5 mps, low repeatability. */
    SHT3X_CMD_START_PERIODIC_1_HIGH   = 0x2130u, /**< 1 mps, high repeatability. */
    SHT3X_CMD_START_PERIODIC_1_MED    = 0x2126u, /**< 1 mps, medium repeatability. */
    SHT3X_CMD_START_PERIODIC_1_LOW    = 0x212Du, /**< 1 mps, low repeatability. */
    SHT3X_CMD_START_PERIODIC_2_HIGH   = 0x2236u, /**< 2 mps, high repeatability. */
    SHT3X_CMD_START_PERIODIC_2_MED    = 0x2220u, /**< 2 mps, medium repeatability. */
    SHT3X_CMD_START_PERIODIC_2_LOW    = 0x222Bu, /**< 2 mps, low repeatability. */
    SHT3X_CMD_START_PERIODIC_4_HIGH   = 0x2334u, /**< 4 mps, high repeatability. */
    SHT3X_CMD_START_PERIODIC_4_MED    = 0x2322u, /**< 4 mps, medium repeatability. */
    SHT3X_CMD_START_PERIODIC_4_LOW    = 0x2329u, /**< 4 mps, low repeatability. */
    SHT3X_CMD_START_PERIODIC_10_HIGH  = 0x2737u, /**< 10 mps, high repeatability. */
    SHT3X_CMD_START_PERIODIC_10_MED   = 0x2721u, /**< 10 mps, medium repeatability. */
    SHT3X_CMD_START_PERIODIC_10_LOW   = 0x272Au, /**< 10 mps, low repeatability. */
    SHT3X_CMD_START_PERIODIC_ART      = 0x2B32u, /**< ART mode (4 Hz, high repeatability). */
    SHT3X_CMD_FETCH_DATA              = 0xE000u  /**< Fetch buffered measurement. */
} SHT3x_PeriodicCommand;

/** @brief Single-shot mode commands. */
typedef enum {
    SHT3X_CMD_READ_SINGLESHOT_CS_HIGH = 0x2C06u, /**< Clock stretch, high repeatability. */
    SHT3X_CMD_READ_SINGLESHOT_CS_MED  = 0x2C0Du, /**< Clock stretch, medium repeatability. */
    SHT3X_CMD_READ_SINGLESHOT_CS_LOW  = 0x2C10u, /**< Clock stretch, low repeatability. */
    SHT3X_CMD_READ_SINGLESHOT_HIGH    = 0x2400u, /**< No clock stretch, high repeatability. */
    SHT3X_CMD_READ_SINGLESHOT_MED     = 0x240Bu, /**< No clock stretch, medium repeatability. */
    SHT3X_CMD_READ_SINGLESHOT_LOW     = 0x2416u  /**< No clock stretch, low repeatability. */
} SHT3x_SingleShotCommand;

/** @brief Control commands. */
typedef enum {
    SHT3X_CMD_BREAK        = 0x3093u, /**< Stop periodic mode, return to idle. */
    SHT3X_CMD_SOFT_RESET   = 0x30A2u, /**< Soft reset via I2C. */
    SHT3X_CMD_HEATER_ON    = 0x306Du, /**< Enable on-chip heater. */
    SHT3X_CMD_HEATER_OFF   = 0x3066u, /**< Disable on-chip heater. */
    SHT3X_CMD_READ_STATUS  = 0xF32Du, /**< Read 16-bit status register. */
    SHT3X_CMD_CLEAR_STATUS = 0x3041u  /**< Clear status register flags. */
} SHT3x_ControlCommand;

#define SHT3X_GENERAL_CALL_ADDR   0x00u  /**< I2C general call address. */
#define SHT3X_GENERAL_CALL_RESET  0x06u  /**< General call reset byte. */

/** @brief Status register bitmasks. */
#define SHT3X_SREG_ALERT_PENDING   (1u << 15) /**< At least one pending alert. */
#define SHT3X_SREG_HEATER_ON       (1u << 13) /**< On-chip heater enabled. */
#define SHT3X_SREG_RH_ALERT        (1u << 11) /**< Humidity tracking alert. */
#define SHT3X_SREG_T_ALERT         (1u << 10) /**< Temperature tracking alert. */
#define SHT3X_SREG_RESET_DETECTED  (1u <<  4) /**< Reset detected since last clear. */
#define SHT3X_SREG_CMD_FAILED      (1u <<  1) /**< Last command not processed. */
#define SHT3X_SREG_CRC_WRITE_FAIL  (1u <<  0) /**< CRC mismatch on last write. */

/** @brief Execution timing constants (ms). */
#define SHT3X_MIN_CMD_INTERVAL_MS  1u   /**< Min delay between commands. */
#define SHT3X_EXEC_POWERUP_MS      2u   /**< Power-up time tPU (max 1.5 ms). */
#define SHT3X_EXEC_SOFT_RESET_MS   2u   /**< Soft reset time tSR (max 1.5 ms). */
#define SHT3X_EXEC_BREAK_MS        1u   /**< Break command execution time. */
#define SHT3X_EXEC_MEAS_LOW_MS     5u   /**< Low repeatability meas time (max 4.5 ms). */
#define SHT3X_EXEC_MEAS_MED_MS     7u   /**< Medium repeatability meas time (max 6.5 ms). */
#define SHT3X_EXEC_MEAS_HIGH_MS    16u  /**< High repeatability meas time (max 15.5 ms). */

#endif /* SHT3X_DEFS_H_. */