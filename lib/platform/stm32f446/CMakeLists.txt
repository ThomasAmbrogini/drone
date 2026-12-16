set(CMSIS_DIR_INCLUDE $ENV{CMSIS_DIR_INCLUDE})
set(CMSIS_DEVICE_INCLUDE $ENV{CMSIS_DEVICE_INCLUDE})
set(CMSIS_DEVICE_SRC $ENV{CMSIS_DEVICE_SRC})

set(STM32F4_SDK_INCLUDE $ENV{STM32F4_SDK_INCLUDE})
set(STM32F4_SDK_SRC $ENV{STM32F4_SDK_SRC})

add_library(stm32f4_vendor STATIC)
target_sources(stm32f4_vendor
    PRIVATE
        ${CMSIS_DEVICE_SRC}/system_stm32f4xx.c
        startup_stm32f446xx.s

        ${STM32F4_SDK_SRC}/stm32f4xx_hal.c
        ${STM32F4_SDK_SRC}/stm32f4xx_hal_cortex.c
        ${STM32F4_SDK_SRC}/stm32f4xx_hal_dma.c
        ${STM32F4_SDK_SRC}/stm32f4xx_hal_gpio.c
        ${STM32F4_SDK_SRC}/stm32f4xx_hal_rcc.c
        ${STM32F4_SDK_SRC}/stm32f4xx_hal_uart.c
        ${STM32F4_SDK_SRC}/stm32f4xx_ll_dma.c
        ${STM32F4_SDK_SRC}/stm32f4xx_ll_gpio.c
        ${STM32F4_SDK_SRC}/stm32f4xx_ll_tim.c
        ${STM32F4_SDK_SRC}/stm32f4xx_ll_rcc.c
        ${STM32F4_SDK_SRC}/stm32f4xx_ll_utils.c
        ${STM32F4_SDK_SRC}/stm32f4xx_ll_pwr.c
)

target_compile_definitions(stm32f4_vendor
    PUBLIC
        STM32F446xx
        USE_FULL_LL_DRIVER
        HSE_VALUE=8000000
)

target_include_directories(stm32f4_vendor
    PUBLIC
        ${CMSIS_DIR_INCLUDE}
        ${CMSIS_DEVICE_INCLUDE}
        ${STM32F4_SDK_INCLUDE}
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(stm32f4_vendor
    PRIVATE
        -ffreestanding
        -ffunction-sections
        -fdata-sections
)

target_sources(coco
    PRIVATE
        hal/hal_pwm_stm32.cc
        hal/hal_uart_stm32.cc
        os/stm32_platform.cc
        os/stm32_sleep.cc
        perf.c
)

target_include_directories(coco
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        hal/
)

target_link_libraries(stm32f4_vendor
    PRIVATE
        LINKER:--gc-sections
)

target_link_libraries(coco
    PUBLIC
        stm32f4_vendor
)

