#include "coco/os/platform.hh"

#include "stm32f4xx.h"
#include "stm32f4xx_hal_cortex.h"
#include "stm32f4xx_ll_system.h"

namespace coco {

void platform_init() {
    SysTick->LOAD  = 0x00FFFFFF;
    SysTick->VAL   = 0UL;
    SysTick->CTRL  = SysTick_CTRL_CLKSOURCE_Msk |
                     SysTick_CTRL_ENABLE_Msk;

    LL_FLASH_EnablePrefetch();
    LL_FLASH_EnableInstCache();
    LL_FLASH_EnableDataCache();

    NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);
}

} // namespace coco

