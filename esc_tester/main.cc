#include "coco/hal/board.hh"
#include "coco/os/platform.hh"
#include "coco/os/sleep.hh"

#include "servo_control.hh"

int main() {
    os::platform_init();
    os::sleep_busy_wait_ms(1000);

    coco::board_init();

    coco::pwm_handle* PWMHandle {coco::pwm_retrieve_instance(coco::pwm_instance::_1)};

    servo::state State {};
    servo::init(&State, PWMHandle);

    while(true) {
    }

    return 5;
}

