#pragma once

#include "coco/types.hh"

#include <cstddef>

namespace coco {

struct uart_handle;

enum class uart_instance {
    _1,
    count,
};

int uart_register_instance(uart_instance UARTInstance, uart_handle* UARTHandle);
uart_handle* uart_retrieve_instance(uart_instance UARTInstance);

int uart_init(uart_handle* UARTHandle);

void uart_enable(uart_handle* UARTHandle);
void uart_disable(uart_handle* UARTHandle);

int uart_write(uart_handle* UARTHandle, const std::byte* buffer, int buffer_size);
int uart_read(uart_handle* UARTHandle, std::byte* buffer, int buffer_size);

int write(uart_handle* UARTHandle, const u8* buffer, int buffer_size);

} // namespace coco

