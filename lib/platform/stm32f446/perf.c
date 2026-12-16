#include "coco/perf.h"

#include "stm32f4xx.h"

uint32_t perf_get_tick(void) {
    return DWT->CYCCNT;
}

