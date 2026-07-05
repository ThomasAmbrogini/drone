#include "coco/hal/board.hh"
#include "coco/hal/pwm.hh"
#include "coco/hal/uart.hh"

#include "coco/assert.h"

#include "hal_pwm_stm32.hh"
#include "hal_uart_stm32.hh"
#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_tim.h"
#include "stm32f4xx_ll_usart.h"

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
    .UARTRegs {USART3},
    .UARTInitParams {
        .BaudRate {115200},
        .DataWidth {LL_USART_DATAWIDTH_8B},
        .StopBits {LL_USART_STOPBITS_1},
        .Parity {LL_USART_PARITY_NONE},
        .TransferDirection {LL_USART_DIRECTION_TX_RX},
        .HardwareFlowControl {LL_USART_HWCONTROL_NONE},
        .OverSampling {LL_USART_OVERSAMPLING_16},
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

int board_init() {
    coco::pwm_register_instance(pwm_instance::_1, &PWMHandle1);
    coco::uart_register_instance(uart_instance::_1, &UARTHandle1);

    return 0;
}

} /* namespace coco */

