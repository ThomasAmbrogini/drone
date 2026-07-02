#include "coco/hal/board.hh"
#include "coco/hal/pwm.hh"

#include "coco/assert.h"

#include "hal_pwm_linux.hh"

namespace coco {

static pwm_mock PWMMocks [] {
    {
        .Name {"PWM Instance 1"},
        .PulseWidthUs {},
    },
};

static pwm_handle PWMHandle1 {
    .PWMInstance {&PWMMocks[0]},
    .PWMChannel {0},
};

int board_init() {
    coco::pwm_register_instance(pwm_instance::_1, &PWMHandle1);

    return 0;
}

} /* namespace coco */

