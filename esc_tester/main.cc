#include "coco/hal/board.hh"
#include "coco/hal/uart.hh"
#include "coco/os/platform.hh"
#include "coco/os/sleep.hh"

#include "servo_control.hh"

#include <cstdint>

int main() {
    os::platform_init();
    os::sleep_busy_wait_ms(1000);

    coco::board_init();

    coco::pwm_handle* PWMHandle {coco::pwm_retrieve_instance(coco::pwm_instance::_1)};

    servo::state State {};
    servo::init(&State, PWMHandle);

    coco::uart_handle* UARTHandle {coco::uart_retrieve_instance(coco::uart_instance::_1)};
    int ret {coco::uart_init(UARTHandle)};
    coco::uart_enable(UARTHandle);

    while(true) {
        std::byte buffer_read[10] {};
        int num_bytes {coco::uart_read(UARTHandle, buffer_read, 4)};
        coco::uart_write(UARTHandle, buffer_read, num_bytes);
        break;
    }

    return 5;
}

