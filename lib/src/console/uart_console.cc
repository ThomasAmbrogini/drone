#include "coco/console/uart_console.hh"

#include "coco/hal/uart.hh"

namespace coco {

void uart_console::init(uart_handle* UARTHandle) {
    UARTHandle_ = UARTHandle;

    if (uart_init(UARTHandle_) != 0) {
        //TODO: what should I do in this case?
    }
    uart_enable(UARTHandle_);
}

void uart_console::write(const char* Buffer, int Size) {
    int ret {uart_write(UARTHandle_, reinterpret_cast<const std::byte*>(Buffer), Size)};
}

int uart_console::read(char* Buffer, int Size) {
    return uart_read(UARTHandle_, reinterpret_cast<std::byte*>(Buffer), Size);
}

} // namespace coco

