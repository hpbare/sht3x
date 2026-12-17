## SHT3x Driver v2.1.0

v2.1.0 adds STM32 port layer, an I2C address getter helper, update CI build checks across core, ESP-IDF, and STM32 targets.

### What's Changed
- **STM32 port layer**: Added `port/STM/` with `SHT3x_STM_Context`, `SHT3x_STM_Init()`, and `SHT3x_STM_*` aliases.
- **I2C address getter**: Added `SHT3x_GetI2cAddress(SHT3x_Handle s)` and `SHT3X_I2C_ADDR_NONE` for invalid/unset handles.
- **CI build**: Update GitHub Actions workflow to build-test the generic core library, ESP-IDF port, and STM32 port.
- **ESP Component**: Excluded `port/STM/**/*` from `idf_component.yml`.

### Installation
ESP-IDF Component Registry:
```bash
idf.py add-dependency "hpbare/sht3x^2.1.0"
```
CMake (STM32CubeMX / Generic):
```cmake
add_subdirectory(sht3x)
target_link_libraries(your_app PRIVATE sht3x)
```
Or compile `sht3x.c` directly with `include/` in your build system.
