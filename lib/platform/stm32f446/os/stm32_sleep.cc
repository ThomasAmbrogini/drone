#include "coco/os/sleep.hh"
#include "coco/types.hh"

#include "stm32f4xx.h"

namespace coco {

void sleep_busy_wait_us(int duration_us) {
    int duration_ticks {static_cast<int>(static_cast<u64>(duration_us) * SystemCoreClock / 1000000)};
    int elapsed_time_ticks {};
    u32 load_value {SysTick->LOAD};

    u32 time_start {SysTick->VAL};
    while (elapsed_time_ticks < duration_ticks) {
        u32 time_now {SysTick->VAL};

        if (time_now < time_start) {
            elapsed_time_ticks += time_start - time_now;
        } else {
            elapsed_time_ticks += load_value - time_now + time_start + 1;
        }

        time_start = time_now;
    }
}

void sleep_busy_wait_ms(int duration_ms) {
    sleep_busy_wait_us(duration_ms * 1000);
}

} // namespace coco

