#include "sht3x.h"
#include "sht3x_priv.h"
#include "sht3x_types.h"
#include "sht3x_defs.h"

#include <stdlib.h>

#define SHT3X_CRC_POLY   0x31u                  /**< CRC-8 polynomial: x^8 + x^5 + x^4 + 1 */
#define SHT3X_CRC_INIT   0xFFu                  /**< CRC-8 initial value */
#define SHT3X_MAX_WORDS  2u                     /**< Max data words per read */
#define SHT3X_BUF_SIZE   (SHT3X_MAX_WORDS * 3u) /**< 2 data bytes + 1 CRC byte per word */


/** @brief Compute CRC-8 checksum over a byte array. Return computed CRC-8 value. */
static uint8_t _sht3x_crc8(const uint8_t *data, size_t len) {
    uint8_t crc = SHT3X_CRC_INIT;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 0x80u) ? ((uint8_t)(crc << 1) ^ SHT3X_CRC_POLY) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

/** @brief Send a 16-bit command word over I2C (MSB first). */
static SHT3x_Status _sht3x_send_cmd(SHT3x_Handle s, uint16_t cmd) {
    uint8_t buffer[2] = {
        (uint8_t)(cmd >> 8),
        (uint8_t)(cmd & 0xFF)
    };
    return (s->i2c_write(s, buffer, 2) == 0) ? SHT3X_OK : SHT3X_ERROR_I2C;
}

/** @brief Send a 16-bit command word and wait exec_ms milliseconds. */
static SHT3x_Status _sht3x_send_cmd_with_delay(SHT3x_Handle s, uint16_t cmd, uint32_t exec_ms) {
    SHT3x_Status e = _sht3x_send_cmd(s, cmd);
    if (e == SHT3X_OK) {
        s->delay_ms(exec_ms);
    }
    return e;
}

/** @brief Read n_words 16-bit words from sensor and verify CRC-8 for each word. */
static SHT3x_Status _sht3x_read_words(SHT3x_Handle s, uint16_t *words, size_t n_words) {
    if (n_words == 0u || n_words > SHT3X_MAX_WORDS) {
        return SHT3X_ERROR_INVALID_ARG;
    }

    uint8_t buffer[SHT3X_BUF_SIZE];

    if (s->i2c_read(s, buffer, n_words * 3u) != 0) {
        return SHT3X_ERROR_I2C;
    }

    for (size_t i = 0; i < n_words; i++) {
        uint8_t *p = &buffer[i * 3u];
        if (_sht3x_crc8(p, 2) != p[2]) {
            return SHT3X_ERROR_CRC;
        }
        words[i] = ((uint16_t)p[0] << 8) | p[1];
    }

    return SHT3X_OK;
}

/** @brief Resolve the single-shot command code for repeatability and clock-stretch mode. */
static uint16_t _sht3x_read_singleshot_cmd(SHT3x_Repeatability rep, bool clock_stretch_enabled) {
    if (clock_stretch_enabled) {
        switch (rep) {
            case SHT3X_REPEAT_HIGH:   return SHT3X_CMD_READ_SINGLESHOT_CS_HIGH;
            case SHT3X_REPEAT_MEDIUM: return SHT3X_CMD_READ_SINGLESHOT_CS_MED;
            default:                  return SHT3X_CMD_READ_SINGLESHOT_CS_LOW;
        }
    } else {
        switch (rep) {
            case SHT3X_REPEAT_HIGH:   return SHT3X_CMD_READ_SINGLESHOT_HIGH;
            case SHT3X_REPEAT_MEDIUM: return SHT3X_CMD_READ_SINGLESHOT_MED;
            default:                  return SHT3X_CMD_READ_SINGLESHOT_LOW;
        }
    }
}

/** @brief Resolve the periodic-mode command code for MPS rate and repeatability. */
static uint16_t _sht3x_start_periodic_cmd(SHT3x_MPS mps, SHT3x_Repeatability rep) {
    switch (mps) {
        case SHT3X_MPS_05:
            switch (rep) {
                case SHT3X_REPEAT_HIGH:   return SHT3X_CMD_START_PERIODIC_0_5_HIGH;
                case SHT3X_REPEAT_MEDIUM: return SHT3X_CMD_START_PERIODIC_0_5_MED;
                default:                  return SHT3X_CMD_START_PERIODIC_0_5_LOW;
            }
        case SHT3X_MPS_1:
            switch (rep) {
                case SHT3X_REPEAT_HIGH:   return SHT3X_CMD_START_PERIODIC_1_HIGH;
                case SHT3X_REPEAT_MEDIUM: return SHT3X_CMD_START_PERIODIC_1_MED;
                default:                  return SHT3X_CMD_START_PERIODIC_1_LOW;
            }
        case SHT3X_MPS_2:
            switch (rep) {
                case SHT3X_REPEAT_HIGH:   return SHT3X_CMD_START_PERIODIC_2_HIGH;
                case SHT3X_REPEAT_MEDIUM: return SHT3X_CMD_START_PERIODIC_2_MED;
                default:                  return SHT3X_CMD_START_PERIODIC_2_LOW;
            }
        case SHT3X_MPS_4:
            switch (rep) {
                case SHT3X_REPEAT_HIGH:   return SHT3X_CMD_START_PERIODIC_4_HIGH;
                case SHT3X_REPEAT_MEDIUM: return SHT3X_CMD_START_PERIODIC_4_MED;
                default:                  return SHT3X_CMD_START_PERIODIC_4_LOW;
            }
        default: /* SHT3X_MPS_10 */
            switch (rep) {
                case SHT3X_REPEAT_HIGH:   return SHT3X_CMD_START_PERIODIC_10_HIGH;
                case SHT3X_REPEAT_MEDIUM: return SHT3X_CMD_START_PERIODIC_10_MED;
                default:                  return SHT3X_CMD_START_PERIODIC_10_LOW;
            }
    }
}

/** @brief Return single-shot measurement wait time in milliseconds. */
static uint32_t _sht3x_meas_delay_ms(SHT3x_Repeatability rep) {
    switch (rep) {
        case SHT3X_REPEAT_HIGH:   return SHT3X_EXEC_MEAS_HIGH_MS;
        case SHT3X_REPEAT_MEDIUM: return SHT3X_EXEC_MEAS_MED_MS;
        default:                  return SHT3X_EXEC_MEAS_LOW_MS;
    }
}

/** @brief Validate all fields of a device handle before use. Return true on valid, false on fail. */
static bool _sht3x_is_valid(SHT3x_Handle s) {
    if (!s || !(s->delay_ms) || !(s->i2c_read) || !(s->i2c_write)) {
        return false;
    }
    if (s->address != SHT3X_I2C_ADDR_VDD && s->address != SHT3X_I2C_ADDR_VSS) {
        return false;
    }
    if (s->mode != SHT3X_MODE_SINGLE_SHOT && s->mode != SHT3X_MODE_PERIODIC) {
        return false;
    }
    if (s->repeatability != SHT3X_REPEAT_LOW && s->repeatability != SHT3X_REPEAT_MEDIUM && s->repeatability != SHT3X_REPEAT_HIGH) {
        return false;
    }
    if (s->mode == SHT3X_MODE_PERIODIC && s->mps > SHT3X_MPS_10) {
        return false;
    }
    return true;
}

SHT3x_Handle SHT3x_Init(const SHT3x_Config *config) {
    if (!config) {
        return NULL;
    }
    SHT3x_Handle sht3x = (SHT3x_Handle)calloc(1, sizeof(struct SHT3x_PrivateHandle));
    if (!sht3x) {
        return NULL;
    }

    sht3x->address                    = config->address;
    sht3x->mode                       = config->mode;
    sht3x->mps                        = config->mps;
    sht3x->repeatability              = config->repeatability;
    sht3x->user_ctx                   = config->user_ctx;
    sht3x->flags.enable_art           = config->enable_art ? 1 : 0;
    sht3x->flags.enable_clock_stretch = config->enable_clock_stretch ? 1 : 0;
    sht3x->i2c_read                   = config->i2c_read;
    sht3x->i2c_write                  = config->i2c_write;
    sht3x->delay_ms                   = config->delay_ms;

    if (!_sht3x_is_valid(sht3x)) {
        free(sht3x);
        return NULL;
    }
    return sht3x;
}

void SHT3x_Destroy(SHT3x_Handle s) {
    if (s) {
        free(s);
    }
}

void SHT3x_SetMode(SHT3x_Handle s, SHT3x_MeasurementMode m) {
    if (!s) {
        return;
    }
    s->mode = m;
}

void SHT3x_SetI2cAddress(SHT3x_Handle s, SHT3x_I2cAddress a) {
    if (!s) {
        return;
    }
    s->address = a;
}

void SHT3x_SetRepeatability(SHT3x_Handle s, SHT3x_Repeatability r) {
    if (!s) {
        return;
    }
    s->repeatability = r;
}

void SHT3x_SetMps(SHT3x_Handle s, SHT3x_MPS mps) {
    if (!s) {
        return;
    }
    s->mps = mps;
}

SHT3x_I2cAddress SHT3x_GetI2cAddress(SHT3x_Handle s) {
    if (!s) {
        return SHT3X_I2C_ADDR_NONE;
    }
    return s->address;
}

void SHT3x_EnableArt(SHT3x_Handle s, bool on_off) {
    if (!s) {
        return;
    }
    s->flags.enable_art = on_off;
}

void SHT3x_EnableClockStretch(SHT3x_Handle s, bool on_off) {
    if (!s) {
        return;
    }
    s->flags.enable_clock_stretch = on_off;
}

void *SHT3x_GetUserContext(SHT3x_Handle s) {
    if (!s) {
        return NULL;
    }
    return s->user_ctx;
}

SHT3x_Status SHT3x_StartPeriodicMeasurement(SHT3x_Handle s) {
    if (!_sht3x_is_valid(s)) {
        return SHT3X_ERROR_INVALID_ARG;
    }
    SHT3x_Status st = SHT3X_OK;

    if (s->mode == SHT3X_MODE_PERIODIC) {
        /* Power up. */
        s->delay_ms(SHT3X_EXEC_POWERUP_MS);

        /* Reset. */
        st = SHT3x_SoftReset(s);
        if (st != SHT3X_OK) {
            return st;
        }

        /* Start periodic. */
        uint16_t cmd;
        if (s->flags.enable_art) {
            cmd = SHT3X_CMD_START_PERIODIC_ART;
        } else {
            cmd = _sht3x_start_periodic_cmd(s->mps, s->repeatability);
        }

        st = _sht3x_send_cmd_with_delay(s, cmd, SHT3X_MIN_CMD_INTERVAL_MS);
    } else {
        st = SHT3X_ERROR_INVALID_ARG;
    }
    return st;
}

SHT3x_Status SHT3x_StopPeriodicMeasurement(SHT3x_Handle s) {
    if (!s) {
        return SHT3X_ERROR_INVALID_ARG;
    }
    return _sht3x_send_cmd_with_delay(s, SHT3X_CMD_BREAK, SHT3X_EXEC_BREAK_MS);
}

SHT3x_Status SHT3x_ReadMeasurement(SHT3x_Handle s, SHT3x_MeasurementData *d) {
    if (!s || !d) {
        return SHT3X_ERROR_INVALID_ARG;
    }
    SHT3x_Status st = SHT3X_OK;

    if (s->mode == SHT3X_MODE_PERIODIC) {
        st = _sht3x_send_cmd_with_delay(s, SHT3X_CMD_FETCH_DATA, SHT3X_MIN_CMD_INTERVAL_MS);
    } else if (s->mode == SHT3X_MODE_SINGLE_SHOT) {
        bool clock_stretch = s->flags.enable_clock_stretch;
        uint16_t cmd = _sht3x_read_singleshot_cmd(s->repeatability, clock_stretch);

        if (clock_stretch) {
            st = _sht3x_send_cmd_with_delay(s, cmd, SHT3X_MIN_CMD_INTERVAL_MS);
        } else {
            uint32_t exec_ms = _sht3x_meas_delay_ms(s->repeatability);
            st = _sht3x_send_cmd_with_delay(s, cmd, exec_ms);
        }
    } else {
        st = SHT3X_ERROR_INVALID_ARG;
    }
    if (st != SHT3X_OK) {
        return st;
    } 

    /* CRC check. */
    uint16_t words[SHT3X_MAX_WORDS];
    st = _sht3x_read_words(s, words, 2u);
    if (st != SHT3X_OK) {
        return st;
    }

    /* Convert raw data. */
    d->temperature_c = SHT3X_TEMP_C(words[0]);
    d->humidity_rh   = SHT3X_HUMID_RH(words[1]);

    return SHT3X_OK;
}

SHT3x_Status SHT3x_HeaterEnable(SHT3x_Handle s, bool on_off) {
    if (!s) {
        return SHT3X_ERROR_INVALID_ARG;
    }
    return _sht3x_send_cmd_with_delay(s, on_off ? SHT3X_CMD_HEATER_ON : SHT3X_CMD_HEATER_OFF, SHT3X_MIN_CMD_INTERVAL_MS);
}

SHT3x_Status SHT3x_SoftReset(SHT3x_Handle s) {
    if (!s) {
        return SHT3X_ERROR_INVALID_ARG;
    }
    return _sht3x_send_cmd_with_delay(s, SHT3X_CMD_SOFT_RESET, SHT3X_EXEC_SOFT_RESET_MS);
}

SHT3x_StatusRegister SHT3x_ReadStatusRegister(SHT3x_Handle s) {
    SHT3x_StatusRegister reg = {
        .byte = 0u
    };
    if (!s) {
        return reg;
    }

    if (_sht3x_send_cmd_with_delay(s, SHT3X_CMD_READ_STATUS, SHT3X_MIN_CMD_INTERVAL_MS) != SHT3X_OK) {
        return reg;
    }

    uint16_t words[1];
    if (_sht3x_read_words(s, words, 1u) != SHT3X_OK) {
        return reg;
    }

    reg.byte = words[0];
    return reg;
}

SHT3x_Status SHT3x_ClearStatusRegister(SHT3x_Handle s) {
    if (!s) {
        return SHT3X_ERROR_INVALID_ARG;
    }
    return _sht3x_send_cmd_with_delay(s, SHT3X_CMD_CLEAR_STATUS, SHT3X_MIN_CMD_INTERVAL_MS);
}
