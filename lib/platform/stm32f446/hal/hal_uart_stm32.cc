#include "hal_uart_stm32.hh"

#include "coco/assert.h"
#include "coco/types.hh"

#include "stm32f4xx_hal_dma.h"
#include "stm32f4xx_hal_rcc.h"
#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_dma.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_usart.h"

namespace coco {

namespace stm32 {

static void uart_enable_rcc_clock(USART_TypeDef* USARTRegs);
static bool uart_is_enabled_rcc_clock(USART_TypeDef* USARTRegs);

static void gpio_enable_rcc_clock(GPIO_TypeDef* GPIORegs);

static void dma_enable_rcc_clock(DMA_TypeDef* DMARegs);

} // namespace stm32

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
    USART_TypeDef* UARTRegs {UARTHandle->UARTHandleST.Instance};
    COCO_ASSERT(UARTRegs);

    stm32::uart_enable_rcc_clock(UARTRegs);

    UART_HandleTypeDef* UARTHandleST {&UARTHandle->UARTHandleST};
    if (HAL_UART_Init(UARTHandleST) != 0) {
        return -1;
    }

    stm32::gpio_enable_rcc_clock(UARTHandle->TxPin);
    stm32::gpio_enable_rcc_clock(UARTHandle->RxPin);

    LL_GPIO_Init(UARTHandle->TxPin, &UARTHandle->TxPinConfiguration);
    LL_GPIO_Init(UARTHandle->RxPin, &UARTHandle->RxPinConfiguration);

    DMA_HandleTypeDef* DMAHandleST {&UARTHandle->DMAHandleST};
    DMA_TypeDef* DMARegs {__LL_DMA_GET_INSTANCE(DMAHandleST->Instance)};
    stm32::dma_enable_rcc_clock(DMARegs);

    if (HAL_DMA_Init(DMAHandleST) != 0) {
        //TODO: Error.
    }
    __HAL_LINKDMA(UARTHandleST, hdmatx, *DMAHandleST);

    //TODO: check also for the clocks of dma and gpios
    COCO_ASSERT(stm32::uart_is_enabled_rcc_clock(UARTRegs));

    return 0;
}

void uart_enable(uart_handle* UARTHandle) {
    COCO_ASSERT(UARTHandle);
    USART_TypeDef* UARTRegs {UARTHandle->UARTHandleST.Instance};
    COCO_ASSERT(UARTRegs);
    COCO_ASSERT(stm32::uart_is_enabled_rcc_clock(UARTRegs));

    LL_USART_Enable(UARTRegs);
}

void uart_disable(uart_handle* UARTHandle) {
    COCO_ASSERT(UARTHandle);
    USART_TypeDef* UARTRegs {UARTHandle->UARTHandleST.Instance};
    COCO_ASSERT(UARTRegs);
    COCO_ASSERT(stm32::uart_is_enabled_rcc_clock(UARTRegs));

    LL_USART_Disable(UARTRegs);
}

int uart_write(uart_handle* UARTHandle, const std::byte* buffer, int buffer_size) {
    COCO_ASSERT(UARTHandle);
    USART_TypeDef* UARTRegs {UARTHandle->UARTHandleST.Instance};
    COCO_ASSERT(UARTRegs);

    for (int i = 0; i < buffer_size; ++i) {
        while (!LL_USART_IsActiveFlag_TXE(UARTRegs));

        LL_USART_TransmitData8(UARTRegs, static_cast<u8>(buffer[i]));
    }

    while (!LL_USART_IsActiveFlag_TC(UARTRegs));

    return 0;
}

int write(uart_handle* UARTHandle, const u8* buffer, int buffer_size) {
    return uart_write(UARTHandle, reinterpret_cast<const std::byte*>(buffer), buffer_size);
}

int uart_read(uart_handle* UARTHandle, std::byte* buffer, int buffer_size) {
    COCO_ASSERT(UARTHandle);
    USART_TypeDef* UARTRegs {UARTHandle->UARTHandleST.Instance};
    COCO_ASSERT(UARTRegs);

    int i {0};

    while(i < buffer_size) {
        while(!LL_USART_IsActiveFlag_RXNE(UARTRegs));

        buffer[i] = static_cast<std::byte>(LL_USART_ReceiveData8(UARTRegs));
        ++i;
    }

    return i;
}

namespace stm32 {

static void uart_enable_rcc_clock(USART_TypeDef* USARTRegs) {
    if (USARTRegs == USART3) {
        LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART3);
        return;
    }

    COCO_ASSERT(false);
}

static bool uart_is_enabled_rcc_clock(USART_TypeDef* USARTRegs) {
    if (USARTRegs == USART3) {
        return LL_APB1_GRP1_IsEnabledClock(LL_APB1_GRP1_PERIPH_USART3);
    }

    COCO_ASSERT(false);
    return false;
}

static void gpio_enable_rcc_clock(GPIO_TypeDef* GPIORegs) {
    if (GPIORegs == GPIOD) {
        LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOD);
        return;
    }

    COCO_ASSERT(false);
}

static void dma_enable_rcc_clock(DMA_TypeDef* DMARegs) {
    if (DMARegs == DMA1) {
        __HAL_RCC_DMA1_CLK_ENABLE();
        return;
    }

    COCO_ASSERT(false);
}

} // namespace stm32

} // namespace coco

