cmake_minimum_required(VERSION 4.4)

# 必须在 project() 之前
#set(CMAKE_SYSTEM_NAME Generic)
#set(CMAKE_SYSTEM_PROCESSOR cortex-m7)
set(CMAKE_C_COMPILER "C:/Users/angcyo/AppData/Local/Keil_v5/ARM/ARMCLANG/bin/armclang.exe")
#set(CMAKE_C_COMPILER_TARGET arm-arm-none-eabi)
set(CMAKE_C_FLAGS_INIT "--target=arm-arm-none-eabi -mcpu=cortex-m7")
#set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(gd32_gpio_led C)
set(CMAKE_C_STANDARD 11)

file(GLOB_RECURSE SRCS CONFIGURE_DEPENDS
        User/*.c
        Firmware/GD32H7xx_standard_peripheral/Source/*.c
        Components/*.c
)

# OBJECT 库：先保证代码分析，不做链接
add_library(gd32_code OBJECT ${SRCS}
        Components/led/bsp_gpio_led.h
        Components/systick/systick.h
        Components/usart/bsp_usart.h
        Components/log/log.h
        Components/app.h
        Components/key/bsp_gpio_key.h
        #Components/fatfs/FATFS/diskio.h
        #Components/fatfs/FATFS/ff.h
        #Components/fatfs/FATFS/ffconf.h
        #Components/fatfs/ospi/bsp_ospi.h
        #Components/fatfs/ospi/bsp_ospi_gd25q64.h
        #Components/fatfs/ospi/bsp_ospi_test.h
        Components/fatfs_api.h
        Components/key_api.h
        Components/fatfs/dwt/bsp_dwt_delay.h
        Components/fatfs/ff14b/diskio.h
        Components/fatfs/ff14b/ff.h
        Components/fatfs/ff14b/ffconf.h
        Components/fatfs/ff14b/integer.h
        Components/fatfs/sdio/bsp_sdio.h
        Components/fatfs/sdio/bsp_sdio_sdcard.h
        Components/fatfs/sdio/bsp_sdio_test.h
        Components/util_api.h
)

target_include_directories(gd32_code PRIVATE
        Firmware/CMSIS
        Firmware/CMSIS/GD/GD32H7xx/Include
        Firmware/GD32H7xx_standard_peripheral/Include
        Project
        Project/RTE
        Project/RTE/_gpio_led
        User
        Components
        Components/fatfs
        Components/fatfs/FATFS
        Components/fatfs/ospi
        Components/key
        Components/led
        Components/systick
        Components/usart
        Components/log
        Components/fatfs/dwt
        Components/fatfs/ff14b
        Components/fatfs/sdio
)

# 按 Keil 工程的 Define 栏修改
target_compile_definitions(gd32_code PRIVATE
        GD32H7XX
        USE_STDPERIPH_DRIVER
)