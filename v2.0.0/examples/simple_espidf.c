/* Example: Using SHT3x v2.0.0 driver on ESP32 (ESP-IDF driver/i2c_master.h). */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_log.h"
#include "sht3x.h"

#define I2C_PORT        I2C_NUM_0
#define I2C_SDA_PIN     21
#define I2C_SCL_PIN     22
#define I2C_FREQ_HZ     400000
#define I2C_TIMEOUT_MS  100

static const char *TAG = "sht3x_example";

static int hal_i2c_write(SHT3x_Handle s, const uint8_t *data, size_t len) {
    i2c_master_dev_handle_t i2c_dev = (i2c_master_dev_handle_t)SHT3x_GetUserContext(s);
    if (!i2c_dev) {
        return -1;
    }
    return (i2c_master_transmit(i2c_dev, data, len, I2C_TIMEOUT_MS) == ESP_OK) ? 0 : -1;
}

static int hal_i2c_read(SHT3x_Handle s, uint8_t *data, size_t len) {
    i2c_master_dev_handle_t i2c_dev = (i2c_master_dev_handle_t)SHT3x_GetUserContext(s);
    if (!i2c_dev) {
        return -1;
    }
    return (i2c_master_receive(i2c_dev, data, len, I2C_TIMEOUT_MS) == ESP_OK) ? 0 : -1;
}

static void hal_delay_ms(uint32_t ms) {
    if (ms > 0u) {
        vTaskDelay(pdMS_TO_TICKS(ms) + 1u);
    }
}

static void i2c_init(i2c_master_bus_handle_t *bus_out, i2c_master_dev_handle_t *dev_out) {
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port          = I2C_PORT,
        .sda_io_num        = I2C_SDA_PIN,
        .scl_io_num        = I2C_SCL_PIN,
        .clk_source        = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, bus_out));

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address  = SHT3X_I2C_ADDR_VSS,
        .scl_speed_hz    = I2C_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(*bus_out, &dev_cfg, dev_out));
}

void app_main(void) {
    i2c_master_bus_handle_t bus = NULL;
    i2c_master_dev_handle_t i2c_dev = NULL;
    i2c_init(&bus, &i2c_dev);

    SHT3x_Config cfg = {
        .mode                 = SHT3X_MODE_SINGLE_SHOT,
        .address              = SHT3X_I2C_ADDR_VSS,
        .repeatability        = SHT3X_REPEAT_HIGH,
        .mps                  = SHT3X_MPS_1,
        .enable_art           = false,
        .enable_clock_stretch = false,
        .i2c_read             = hal_i2c_read,
        .i2c_write            = hal_i2c_write,
        .delay_ms             = hal_delay_ms,
        .user_ctx             = i2c_dev,
    };

    SHT3x_Handle dev = SHT3x_Init(&cfg);
    if (!dev) {
        ESP_LOGE(TAG, "SHT3x_Init failed");
        return;
    }

    /* 1. Single-shot readings */
    for (int i = 0; i < 3; i++) {
        SHT3x_MeasurementData data;
        if (SHT3x_ReadMeasurement(dev, &data) == SHT3X_OK) {
            ESP_LOGI(TAG, "[Single-shot %d] T = %.2f C, RH = %.2f %%RH", i, data.temperature_c, data.humidity_rh);
        }
        hal_delay_ms(1000);
    }

    /* 2. Periodic mode */
    SHT3x_SetMode(dev, SHT3X_MODE_PERIODIC);
    if (SHT3x_StartPeriodicMeasurement(dev) == SHT3X_OK) {
        for (int i = 0; i < 3; i++) {
            hal_delay_ms(1000);
            SHT3x_MeasurementData data;
            if (SHT3x_ReadMeasurement(dev, &data) == SHT3X_OK) {
                ESP_LOGI(TAG, "[Periodic %d] T = %.2f C, RH = %.2f %%RH", i, data.temperature_c, data.humidity_rh);
            }
        }
        SHT3x_StopPeriodicMeasurement(dev);
    }

    /* 3. Read status register */
    SHT3x_StatusRegister status = SHT3x_ReadStatusRegister(dev);
    ESP_LOGI(TAG, "Status: 0x%04X (heater=%u, alert=%u)", status.byte, status.bits.heater_status, status.bits.alert_pending_status);

    SHT3x_Destroy(dev);
    (void)i2c_master_bus_rm_device(i2c_dev);
    (void)i2c_del_master_bus(bus);
}
