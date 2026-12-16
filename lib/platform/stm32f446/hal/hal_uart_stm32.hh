#pragma once

#include <coco/hal/uart.hh>

#include "stm32f4xx_hal_dma.h"
#include "stm32f4xx_hal_uart.h"
#include "stm32f4xx_ll_gpio.h"

namespace coco {

struct uart_handle {
    UART_HandleTypeDef UARTHandleST {};

    DMA_HandleTypeDef DMAHandleST {};

    GPIO_TypeDef* TxPin {};
    LL_GPIO_InitTypeDef TxPinConfiguration {};

    GPIO_TypeDef* RxPin {};
    LL_GPIO_InitTypeDef RxPinConfiguration {};
};

} // namespace coco

