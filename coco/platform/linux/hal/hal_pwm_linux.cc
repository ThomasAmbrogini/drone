#include "hal_pwm_linux.hh"

#include "coco/assert.h"

#include <cstdio>

namespace coco {

static pwm_handle* PWMHandles [static_cast<int>(pwm_instance::count)] {};

void pwm_register_instance(pwm_instance Instance, pwm_handle* PWMHandle) {
    COCO_ASSERT(PWMHandles[static_cast<int>(Instance)] == nullptr);
    PWMHandles[static_cast<int>(Instance)] = PWMHandle;
}

pwm_handle* pwm_retrieve_instance(pwm_instance Instance) {
    COCO_ASSERT(PWMHandles[static_cast<int>(Instance)] != nullptr);
    return PWMHandles[static_cast<int>(Instance)];
}

int pwm_init(pwm_handle* PWMHandle) {
    COCO_ASSERT(PWMHandle);

    pwm_mock* Mock {PWMHandle->PWMInstance};
    printf("PWM Instance name: %s\n", Mock->Name);
    return 0;
}

pwm_configuration pwm_get(pwm_handle* PWMHandle) {
    COCO_ASSERT(PWMHandle);

    pwm_mock* Mock {PWMHandle->PWMInstance};
    return pwm_configuration {
        .Enabled {Mock->Enabled},
        .PeriodUs {Mock->PeriodUs},
        .PulseWidthUs {Mock->PulseWidthUs},
    };
}

void pwm_enable(pwm_handle* PWMHandle) {
    COCO_ASSERT(PWMHandle);

    pwm_mock* Mock {PWMHandle->PWMInstance};
    Mock->Enabled = true;
}

void pwm_disable(pwm_handle* PWMHandle) {
    COCO_ASSERT(PWMHandle);

    pwm_mock* Mock {PWMHandle->PWMInstance};
    Mock->Enabled = false;
}

void pwm_change_period(pwm_handle* PWMHandle, int PeriodUs) {
    COCO_ASSERT(PWMHandle);

    pwm_mock* Mock {PWMHandle->PWMInstance};
    Mock->PeriodUs = PeriodUs;
}

void pwm_change_pulse_width(pwm_handle* PWMHandle, int PulseWidthUs) {
    COCO_ASSERT(PWMHandle);

    pwm_mock* Mock {PWMHandle->PWMInstance};
    Mock->PulseWidthUs = PulseWidthUs;
}

} /* namespace coco */
