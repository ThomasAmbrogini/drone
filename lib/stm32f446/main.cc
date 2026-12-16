#include "coco/hal/board.hh"
#include "coco/hal/uart.hh"
#include "coco/os/platform.hh"
#include "coco/os/sleep.hh"
#include "coco/types.hh"
#include "coco/perf.h"

#include "coco/print.hh"

// Runs Function between two memory barriers and returns the elapsed ticks.
template<typename function>
__attribute__((always_inline)) static inline u32 measure_ticks(function&& Function) {
    __asm__ __volatile__("dmb":::"memory");
    const u32 StartTick {perf_get_tick()};
    __asm__ __volatile__("dmb":::"memory");

    Function();

    __asm__ __volatile__("dmb":::"memory");
    const u32 EndTick {perf_get_tick()};
    __asm__ __volatile__("dmb":::"memory");

    return EndTick - StartTick;
}

int main() {
    coco::platform_init();
    coco::sleep_busy_wait_ms(1000);
    coco::board_init();

    const char* hello = "hello";

    volatile u8 Value {7};
    char ProcessedString[100] {};

    coco::uart_handle* UartHandle{coco::uart_retrieve_instance(coco::uart_instance::_1)};

    // Results are volatile globals-in-practice so you can read them from the debugger.
    volatile u32 TicksHook {measure_ticks([&] { coco::concept_print2("Ciao %d\n", Value); })};
    volatile u32 TicksVirtual {measure_ticks([&] { coco::print("Ciao %d\n", Value); })};
    volatile u32 TicksConcept {measure_ticks([&] { coco::concept_print(UartHandle, "Ciao %d\n", Value); })};

    volatile u32 UsVirtual {TicksVirtual / 16};
    volatile u32 UsConcept {TicksConcept / 16};
    volatile u32 UsHook {TicksHook / 16};

    while(true) {
    }
}

