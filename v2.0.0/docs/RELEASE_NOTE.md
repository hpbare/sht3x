## SHT3x Driver v2.0.0

SHT3x Driver v2.0.0 introduces an opaque handle architecture (`SHT3x_Handle`), `user_ctx`-aware I2C HAL callbacks, ART (4 Hz) periodic mode, runtime configuration setters, and a decoded `SHT3x_StatusRegister` union.

### What's Changed
- **Opaque handle & lifecycle**: Added `SHT3x_Init(const SHT3x_Config *config)` and `SHT3x_Destroy(SHT3x_Handle s)` backed by `struct SHT3x_PrivateHandle` in `include/sht3x_priv.h`.
- **Context-aware HAL callbacks**: `SHT3x_I2cWrite` and `SHT3x_I2cRead` now pass `SHT3x_Handle s` so platform callbacks can retrieve handles via `SHT3x_GetUserContext(s)`.
- **Runtime configuration**: Added `SHT3x_SetMode()`, `SHT3x_SetI2cAddress()`, `SHT3x_SetRepeatability()`, `SHT3x_SetMps()`, `SHT3x_EnableArt()`, and `SHT3x_EnableClockStretch()`.
- **ART & explicit control APIs**: Added ART 4 Hz support (`enable_art`), `SHT3x_StartPeriodicMeasurement()`, `SHT3x_StopPeriodicMeasurement()`, and `SHT3x_SoftReset()`.
- **Decoded status register**: `SHT3x_ReadStatusRegister(s)` now returns `SHT3x_StatusRegister` directly with both raw `.byte` and `.bits.*` fields.
- **Header layout**: Moved all headers into `include/` (`sht3x.h`, `sht3x_types.h`, `sht3x_defs.h`, `sht3x_priv.h`).

### Installation
Add the library to your CMake project:
```cmake
add_subdirectory(sht3x)
target_link_libraries(your_app PRIVATE sht3x)
```
Or compile `sht3x.c` directly with `include/` in your build system.
