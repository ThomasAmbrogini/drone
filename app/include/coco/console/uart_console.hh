#pragma once

#include "console.hh"

#include "coco/hal/uart.hh"

namespace coco {

class uart_console : public console {
public:
    virtual void init(uart_handle* UARTHandle);

    virtual void write(const char* Buffer, int Size) override;
    virtual int read(char* Buffer, int Size) override;

private:
    uart_handle* UARTHandle_ {};
};

}

