#include "coco/print.hh"

#include <stdarg.h>

#define my_va_arg(pointer, type) ({ \
    type* type_pointer = (type*) pointer; \
    pointer = ((int*)pointer) + 1; \
    *type_pointer; \
})

namespace coco {

extern "C" {
static void print_asm_style_(const char* Format, const int* FirstVariadicArgument);
}

console* GlobalConsole {};

void print_register_console(console* Console) {
    GlobalConsole = Console;
}

namespace impl {

void print(const char* String, int StringSize) {
    GlobalConsole->write(String, StringSize);
}

}

} // namespace coco
