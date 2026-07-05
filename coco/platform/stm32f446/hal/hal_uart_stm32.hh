#pragma once

#include <coco/hal/uart.hh>

#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_usart.h"

namespace coco {

struct uart_handle {
    USART_TypeDef* UARTRegs {};
    LL_USART_InitTypeDef UARTInitParams {};

    GPIO_TypeDef* TxPin {};
    LL_GPIO_InitTypeDef TxPinConfiguration {};

    GPIO_TypeDef* RxPin {};
    LL_GPIO_InitTypeDef RxPinConfiguration {};
};

} /* namespace coco */

