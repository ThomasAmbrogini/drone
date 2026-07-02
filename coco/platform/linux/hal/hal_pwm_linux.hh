#pragma once

#include "coco/hal/pwm.hh"

namespace coco {

struct pwm_mock {
    const char* Name {};
    bool Enabled {};
    int PeriodUs {};
    int PulseWidthUs {};
};

struct pwm_handle {
    pwm_mock* PWMInstance {};
    int PWMChannel {};
};

} /* namespace coco */

