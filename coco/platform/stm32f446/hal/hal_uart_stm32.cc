#include "hal_uart_stm32.hh"

#include "coco/assert.h"

#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_usart.h"

namespace coco {

namespace stm32 {

static void uart_enable_rcc_clock(USART_TypeDef* Usart);
static bool uart_is_enabled_rcc_clock(USART_TypeDef* Usart);

static void gpio_enable_rcc_clock(GPIO_TypeDef* GPIO);

} /* namespace stm32 */

static uart_handle* UARTHandles [static_cast<int>(uart_instance::count)] {};

int uart_register_instance(uart_instance UARTInstance, uart_handle* UARTHandle) {
    COCO_ASSERT(UARTHandles[static_cast<int>(UARTInstance)] == nullptr);
    UARTHandles[static_cast<int>(UARTInstance)] = UARTHandle;
    return 0;
}

uart_handle* uart_retrieve_instance(uart_instance UARTInstance) {
    COCO_ASSERT(UARTHandles[static_cast<int>(UARTInstance)]);
    return UARTHandles[static_cast<int>(UARTInstance)];
}

int uart_init(uart_handle* UARTHandle) {
    COCO_ASSERT(UARTHandle);
    COCO_ASSERT(UARTHandle->UARTRegs);

    stm32::uart_enable_rcc_clock(UARTHandle->UARTRegs);

    if (LL_USART_Init(UARTHandle->UARTRegs, &UARTHandle->UARTInitParams) != SUCCESS) {
        return -1;
    }

    stm32::gpio_enable_rcc_clock(UARTHandle->TxPin);
    stm32::gpio_enable_rcc_clock(UARTHandle->RxPin);

    LL_GPIO_Init(UARTHandle->TxPin, &UARTHandle->TxPinConfiguration);
    LL_GPIO_Init(UARTHandle->RxPin, &UARTHandle->RxPinConfiguration);

    COCO_ASSERT(stm32::uart_is_enabled_rcc_clock(UARTHandle->UARTRegs));

    return 0;
}

void uart_enable(uart_handle* UARTHandle) {
    COCO_ASSERT(UARTHandle);
    COCO_ASSERT(UARTHandle->UARTRegs);
    COCO_ASSERT(stm32::uart_is_enabled_rcc_clock(UARTHandle->UARTRegs));

    LL_USART_Enable(UARTHandle->UARTRegs);
}

void uart_disable(uart_handle* UARTHandle) {
    COCO_ASSERT(UARTHandle);
    COCO_ASSERT(UARTHandle->UARTRegs);
    COCO_ASSERT(stm32::uart_is_enabled_rcc_clock(UARTHandle->UARTRegs));

    LL_USART_Disable(UARTHandle->UARTRegs);
}

int uart_write(uart_handle* UARTHandle, const std::byte* buffer, int buffer_size) {
    for (int i = 0; i < buffer_size; ++i) {
        while (!LL_USART_IsActiveFlag_TXE(UARTHandle->UARTRegs));

        LL_USART_TransmitData8(UARTHandle->UARTRegs, static_cast<uint8_t>(buffer[i]));
    }

    while (!LL_USART_IsActiveFlag_TC(UARTHandle->UARTRegs));

    return 0;
}

int uart_read(uart_handle* UARTHandle, std::byte* buffer, int buffer_size) {
    int i {0};

    while(i < buffer_size) {
        while(!LL_USART_IsActiveFlag_RXNE(UARTHandle->UARTRegs));

        buffer[i] = static_cast<std::byte>(LL_USART_ReceiveData8(UARTHandle->UARTRegs));
        ++i;
    }

    return i;
}

namespace stm32 {

void uart_enable_rcc_clock(USART_TypeDef* Usart) {
    if (Usart == USART3) {
        LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART3);
        return;
    }

    COCO_ASSERT(false);
}

bool uart_is_enabled_rcc_clock(USART_TypeDef* Usart) {
    if (Usart == USART3) {
        return LL_APB1_GRP1_IsEnabledClock(LL_APB1_GRP1_PERIPH_USART3);
    }

    COCO_ASSERT(false);
    return false;
}

void gpio_enable_rcc_clock(GPIO_TypeDef* GPIO) {
        if (GPIO == GPIOD) {
            LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOD);
            return;
        }

        COCO_ASSERT(false);
}

} /* namespace stm32 */

} /* namespace coco */

