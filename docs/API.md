# SHT3x API Reference
Include `"sht3x.h"` in application code (pulls in `"sht3x_types.h"`).

## Contents
- [Types & Enumerations](#types--enumerations)
  - [SHT3x_Handle](#sht3x_handle)
  - [SHT3x_Status](#sht3x_status)
  - [SHT3x_I2cAddress](#sht3x_i2caddress)
  - [SHT3x_MeasurementMode](#sht3x_measurementmode)
  - [SHT3x_Repeatability](#sht3x_repeatability)
  - [SHT3x_MPS](#sht3x_mps)
  - [SHT3x_StatusRegister](#sht3x_statusregister)
  - [SHT3x_MeasurementData](#sht3x_measurementdata)
  - [SHT3x_Config](#sht3x_config)
- [HAL Callbacks](#hal-callbacks)
  - [SHT3x_I2cWrite](#sht3x_i2cwrite)
  - [SHT3x_I2cRead](#sht3x_i2cread)
  - [SHT3x_DelayMs](#sht3x_delayms)
- [Functions](#functions)
  - [Lifecycle](#lifecycle)
    - [SHT3x_Init](#sht3x_init)
    - [SHT3x_Destroy](#sht3x_destroy)
  - [Configuration & Context](#configuration--context)
    - [SHT3x_SetMode](#sht3x_setmode)
    - [SHT3x_SetI2cAddress](#sht3x_seti2caddress)
    - [SHT3x_GetI2cAddress](#sht3x_geti2caddress)
    - [SHT3x_SetRepeatability](#sht3x_setrepeatability)
    - [SHT3x_SetMps](#sht3x_setmps)
    - [SHT3x_EnableArt](#sht3x_enableart)
    - [SHT3x_EnableClockStretch](#sht3x_enableclockstretch)
    - [SHT3x_GetUserContext](#sht3x_getusercontext)
  - [Measurement & Control](#measurement--control)
    - [SHT3x_StartPeriodicMeasurement](#sht3x_startperiodicmeasurement)
    - [SHT3x_StopPeriodicMeasurement](#sht3x_stopperiodicmeasurement)
    - [SHT3x_ReadMeasurement](#sht3x_readmeasurement)
    - [SHT3x_HeaterEnable](#sht3x_heaterenable)
    - [SHT3x_SoftReset](#sht3x_softreset)
    - [SHT3x_ReadStatusRegister](#sht3x_readstatusregister)
    - [SHT3x_ClearStatusRegister](#sht3x_clearstatusregister)

## Types & Enumerations
### SHT3x_Handle
Opaque pointer (`struct SHT3x_PrivateHandle *`) to an SHT3x device instance.

### SHT3x_Status
| Enumerator | Value | Description |
| --- | --- | --- |
| SHT3X_OK | 0 | Operation completed successfully |
| SHT3X_ERROR_INVALID_ARG | -1 | Invalid argument |
| SHT3X_ERROR_CRC | -2 | CRC-8 validation failed |
| SHT3X_ERROR_I2C | -3 | I2C bus communication error |
| SHT3X_ERROR_NOT_INIT | -4 | Driver not initialized |
| SHT3X_ERROR_NO_MEM | -5 | Memory allocation failed |

### SHT3x_I2cAddress
| Enumerator | Value | Description |
| --- | --- | --- |
| SHT3X_I2C_ADDR_VSS | 0x44 | ADDR pin connected to VSS (default) |
| SHT3X_I2C_ADDR_VDD | 0x45 | ADDR pin connected to VDD |

### SHT3x_MeasurementMode
| Enumerator | Value | Description |
| --- | --- | --- |
| SHT3X_MODE_SINGLE_SHOT | 0 | On-demand single measurement |
| SHT3X_MODE_PERIODIC | 1 | Autonomous periodic measurement |

### SHT3x_Repeatability
| Enumerator | Value | Description |
| --- | --- | --- |
| SHT3X_REPEAT_LOW | 0 | Low repeatability (fastest, lowest power) |
| SHT3X_REPEAT_MEDIUM | 1 | Medium repeatability |
| SHT3X_REPEAT_HIGH | 2 | High repeatability (slowest, highest accuracy) |

### SHT3x_MPS
| Enumerator | Value | Description |
| --- | --- | --- |
| SHT3X_MPS_05 | 0 | 0.5 measurements per second |
| SHT3X_MPS_1 | 1 | 1 measurement per second |
| SHT3X_MPS_2 | 2 | 2 measurements per second |
| SHT3X_MPS_4 | 3 | 4 measurements per second |
| SHT3X_MPS_10 | 4 | 10 measurements per second |

### SHT3x_StatusRegister
16-bit status register union (`byte` for raw access, `bits` for decoded flags; bits 3:2, 9:5, 12, 14 are reserved):
| Bit | Field (`bits.*`) | Meaning |
| --- | --- | --- |
| 0 | write_data_checksum_status | 0: last write CRC OK, 1: failed |
| 1 | command_status | 0: last command OK, 1: not processed |
| 4 | system_reset_detected | 0: no reset, 1: reset detected |
| 10 | t_tracking_alert | 0: no alert, 1: temperature alert |
| 11 | rh_tracking_alert | 0: no alert, 1: humidity alert |
| 13 | heater_status | 0: heater off, 1: heater on |
| 15 | alert_pending_status | 0: no pending alert, 1: alert pending |

### SHT3x_MeasurementData
| Field | Type | Description |
| --- | --- | --- |
| temperature_c | float | Temperature in degrees Celsius |
| humidity_rh | float | Relative humidity in percent (%RH) |

### SHT3x_Config
| Field | Type | Description |
| --- | --- | --- |
| mode | [SHT3x_MeasurementMode](#sht3x_measurementmode) | Operating mode (single-shot or periodic) |
| address | [SHT3x_I2cAddress](#sht3x_i2caddress) | 7-bit I2C device address |
| repeatability | [SHT3x_Repeatability](#sht3x_repeatability) | Measurement repeatability level |
| mps | [SHT3x_MPS](#sht3x_mps) | Periodic rate (measurements per second) |
| enable_art | bool | Enable ART 4 Hz mode (periodic only) |
| enable_clock_stretch | bool | Enable clock stretching (single-shot only) |
| i2c_read | [SHT3x_I2cRead](#sht3x_i2cread) | Platform I2C read callback |
| i2c_write | [SHT3x_I2cWrite](#sht3x_i2cwrite) | Platform I2C write callback |
| delay_ms | [SHT3x_DelayMs](#sht3x_delayms) | Platform millisecond delay callback |
| user_ctx | void * | Optional user context pointer |

## HAL Callbacks
### SHT3x_I2cWrite
```c
typedef int (*SHT3x_I2cWrite)(SHT3x_Handle s, const uint8_t *data, size_t len);
```
Write `len` bytes from `data` over I2C. Returns 0 on success, non-zero on error. Use [SHT3x_GetUserContext](#sht3x_getusercontext) to retrieve platform handles.

### SHT3x_I2cRead
```c
typedef int (*SHT3x_I2cRead)(SHT3x_Handle s, uint8_t *data, size_t len);
```
Read `len` bytes into `data` over I2C. Returns 0 on success, non-zero on error. Use [SHT3x_GetUserContext](#sht3x_getusercontext) to retrieve platform handles.

### SHT3x_DelayMs
```c
typedef void (*SHT3x_DelayMs)(uint32_t ms);
```
Blocking delay for `ms` milliseconds.

## Functions
### Lifecycle
#### SHT3x_Init
```c
SHT3x_Handle SHT3x_Init(const SHT3x_Config *config);
```
Allocate and initialize a handle from `config`. Returns NULL if `config` is NULL or allocation fails.

#### SHT3x_Destroy
```c
void SHT3x_Destroy(SHT3x_Handle s);
```
Free the handle (no-op if NULL).

### Configuration & Context
All setters are no-ops if `s` is NULL.

#### SHT3x_SetMode
```c
void SHT3x_SetMode(SHT3x_Handle s, SHT3x_MeasurementMode m);
```
Set operating mode (SHT3X_MODE_SINGLE_SHOT or SHT3X_MODE_PERIODIC).

#### SHT3x_SetI2cAddress
```c
void SHT3x_SetI2cAddress(SHT3x_Handle s, SHT3x_I2cAddress a);
```
Set 7-bit I2C device address.

#### SHT3x_GetI2cAddress
```c
void SHT3x_GetI2cAddress(SHT3x_Handle s, SHT3x_I2cAddress a);
```
Get I2C address from handle.

#### SHT3x_SetRepeatability
```c
void SHT3x_SetRepeatability(SHT3x_Handle s, SHT3x_Repeatability r);
```
Set measurement repeatability level.

#### SHT3x_SetMps
```c
void SHT3x_SetMps(SHT3x_Handle s, SHT3x_MPS mps);
```
Set periodic measurement rate (measurements per second).

#### SHT3x_EnableArt
```c
void SHT3x_EnableArt(SHT3x_Handle s, bool on_off);
```
Enable or disable ART (4 Hz) in periodic mode.

#### SHT3x_EnableClockStretch
```c
void SHT3x_EnableClockStretch(SHT3x_Handle s, bool on_off);
```
Enable or disable I2C clock stretching in single-shot mode.

#### SHT3x_GetUserContext
```c
void *SHT3x_GetUserContext(SHT3x_Handle s);
```
Return `user_ctx` stored in `s`, or NULL if `s` is NULL.

### Measurement & Control
#### SHT3x_StartPeriodicMeasurement
```c
SHT3x_Status SHT3x_StartPeriodicMeasurement(SHT3x_Handle s);
```
Validate handle, soft-reset sensor, and start periodic mode (ART 4 Hz if `enable_art` is true, otherwise `mps` and `repeatability`).
- Returns: SHT3X_OK, SHT3X_ERROR_INVALID_ARG, SHT3X_ERROR_I2C.

#### SHT3x_StopPeriodicMeasurement
```c
SHT3x_Status SHT3x_StopPeriodicMeasurement(SHT3x_Handle s);
```
Send BREAK command to stop periodic mode and return sensor to idle.
- Returns: SHT3X_OK, SHT3X_ERROR_INVALID_ARG, SHT3X_ERROR_I2C.

#### SHT3x_ReadMeasurement
```c
SHT3x_Status SHT3x_ReadMeasurement(SHT3x_Handle s, SHT3x_MeasurementData *d);
```
Trigger (single-shot) or fetch (periodic) measurement, verify CRC-8, and store temperature (C) and humidity (%RH) in `d`.
- Returns: SHT3X_OK, SHT3X_ERROR_INVALID_ARG, SHT3X_ERROR_I2C, SHT3X_ERROR_CRC.

#### SHT3x_HeaterEnable
```c
SHT3x_Status SHT3x_HeaterEnable(SHT3x_Handle s, bool on_off);
```
Enable (true) or disable (false) the on-chip heater.
- Returns: SHT3X_OK, SHT3X_ERROR_INVALID_ARG, SHT3X_ERROR_I2C.

#### SHT3x_SoftReset
```c
SHT3x_Status SHT3x_SoftReset(SHT3x_Handle s);
```
Send soft-reset command (0x30A2) and wait SHT3X_EXEC_SOFT_RESET_MS.
- Returns: SHT3X_OK, SHT3X_ERROR_INVALID_ARG, SHT3X_ERROR_I2C.

#### SHT3x_ReadStatusRegister
```c
SHT3x_StatusRegister SHT3x_ReadStatusRegister(SHT3x_Handle s);
```
Read 16-bit status register with CRC-8 check.
- Returns: [SHT3x_StatusRegister](#sht3x_statusregister) value, or 0 on error.

#### SHT3x_ClearStatusRegister
```c
SHT3x_Status SHT3x_ClearStatusRegister(SHT3x_Handle s);
```
Clear all alert and error flags in the status register.
- Returns: SHT3X_OK, SHT3X_ERROR_INVALID_ARG, SHT3X_ERROR_I2C.
