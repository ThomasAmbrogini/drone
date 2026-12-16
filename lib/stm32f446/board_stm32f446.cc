#include "coco/assert.h"
#include "coco/console/uart_console.hh"
#include "coco/hal/board.hh"
#include "coco/hal/pwm.hh"
#include "coco/hal/uart.hh"
#include "coco/print.hh"

#include "hal_pwm_stm32.hh"
#include "hal_uart_stm32.hh"

#include "stm32f4xx_hal_dma.h"
#include "stm32f4xx_ll_rcc.h"
#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_tim.h"
#include "stm32f4xx_ll_usart.h"
#include "system_stm32f4xx.h"

namespace coco {

static pwm_handle PWMHandle1 {
    .PWMInstance {TIM5},
    .PWMChannel {LL_TIM_CHANNEL_CH1},

    .GPIOHandle {GPIOA},
    .GPIOInit {
        .Pin {LL_GPIO_PIN_0},
        .Mode {LL_GPIO_MODE_ALTERNATE},
        .Speed {LL_GPIO_SPEED_FREQ_HIGH},
        .OutputType {LL_GPIO_OUTPUT_PUSHPULL},
        .Pull {LL_GPIO_PULL_NO},
        .Alternate {LL_GPIO_AF_2},
    },
};

static uart_handle UARTHandle1 {
    .UARTHandleST = {
        .Instance = USART3,
        .Init = {
            .BaudRate {115200},
            .WordLength {UART_WORDLENGTH_8B},
            .StopBits {UART_STOPBITS_1},
            .Parity {UART_PARITY_NONE},
            .Mode {UART_MODE_TX_RX},
            .HwFlowCtl {UART_HWCONTROL_NONE},
            .OverSampling {UART_OVERSAMPLING_16},
        },
    },

    .DMAHandleST {
        .Instance {DMA1_Stream3},
        .Init {
            .Channel             = DMA_CHANNEL_5,
            .Direction           = DMA_MEMORY_TO_PERIPH,
            .PeriphInc           = DMA_PINC_DISABLE,
            .MemInc              = DMA_MINC_ENABLE,
            .PeriphDataAlignment = DMA_PDATAALIGN_BYTE,
            .MemDataAlignment    = DMA_MDATAALIGN_BYTE,
            .Mode                = DMA_NORMAL,
            .Priority            = DMA_PRIORITY_LOW,
            .FIFOMode            = DMA_FIFOMODE_ENABLE,
            .FIFOThreshold       = DMA_FIFO_THRESHOLD_FULL,
            .MemBurst            = DMA_MBURST_INC16,
            .PeriphBurst         = DMA_PBURST_SINGLE,
        },
    },

    .TxPin {GPIOD},
    .TxPinConfiguration {
        .Pin {LL_GPIO_PIN_8},
        .Mode {LL_GPIO_MODE_ALTERNATE},
        .Speed {LL_GPIO_SPEED_FREQ_HIGH},
        .OutputType {LL_GPIO_OUTPUT_PUSHPULL},
        .Pull {LL_GPIO_PULL_NO},
        .Alternate {LL_GPIO_AF_7},
    },

    .RxPin {GPIOD},
    .RxPinConfiguration {
        .Pin {LL_GPIO_PIN_9},
        .Mode {LL_GPIO_MODE_ALTERNATE},
        .Speed {LL_GPIO_SPEED_FREQ_HIGH},
        .OutputType {LL_GPIO_OUTPUT_PUSHPULL},
        .Pull {LL_GPIO_PULL_NO},
        .Alternate {LL_GPIO_AF_7},
    },
};


namespace impl {

static uart_console GlobalUARTConsole {};

void _concept_print(const u8* String, int StringLen) {
    write(&UARTHandle1, String, StringLen);
}

} // namespace impl

int board_init() {
    SystemCoreClockUpdate();

    coco::pwm_register_instance(pwm_instance::_1, &PWMHandle1);
    coco::uart_register_instance(uart_instance::_1, &UARTHandle1);

    //TODO: should I place those things inside the init?
    NVIC_SetPriority(DMA1_Stream3_IRQn, 2);
    NVIC_EnableIRQ(DMA1_Stream3_IRQn);
    NVIC_SetPriority(USART1_IRQn, 2);
    NVIC_EnableIRQ(USART1_IRQn);

    impl::GlobalUARTConsole.init(&UARTHandle1);
    print_register_console(&impl::GlobalUARTConsole);

    return 0;
}

} // namespace coco

