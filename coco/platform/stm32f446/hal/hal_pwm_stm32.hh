#pragma once

#include "coco/hal/pwm.hh"

#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_tim.h"

namespace coco {

struct pwm_handle {
    TIM_TypeDef* PWMInstance {};
    int PWMChannel {};

    GPIO_TypeDef* GPIOHandle {};
    LL_GPIO_InitTypeDef GPIOInit {};
};

} /* namespace coco */

