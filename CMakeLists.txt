if(ESP_PLATFORM)
    idf_component_register(
        SRCS "sht3x.c" "port/ESP/sht3x_esp.c"
        INCLUDE_DIRS "include" "port/ESP/include"
        REQUIRES esp_driver_i2c
    )
else()
    add_library(sht3x STATIC sht3x.c)
    target_include_directories(sht3x PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
endif()
