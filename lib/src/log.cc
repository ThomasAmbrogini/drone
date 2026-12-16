#include "coco/log.hh"

#include "coco/hal/uart.hh"
#include "coco/types.hh"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define LOG_BUFFER_SIZE (8 * 1024)
#define LOG_LINE_MAX_LEN 128U
#define LOG_RECORD_LEN 64

namespace coco {

enum class record_state {
    EMPTY,
    ASSIGNED,
};

struct record_info {
    uint32_t StartIdx {};
    uint32_t EndIdx {};
    record_state State {record_state::EMPTY};
};

struct record_queue {
    record_info RecordInfo[LOG_RECORD_LEN] {};
    uint32_t Tail {};
    uint32_t Head {};
};

static log_level GlobalLogEvel {log_level::INFO};
static constexpr const char GlobalLogEvelTag[] { 'E', 'W', 'I', 'D' };

static char GlobalLogBuffer[LOG_BUFFER_SIZE] {0};

static uint32_t GlobalLogBufferHead {0};
static volatile uint32_t GlobalLogBufferTail {0};

static record_queue GlobalRecordsToBeCommitted {0};

static volatile bool GlobalRecordNotCompletelyTransmitted {false};

static volatile uint32_t GlobalTransmissionGoingOn {false};

static DMA_HandleTypeDef GlobalHDMAUsart1TX {0};

static uart_handle* GlobalLogUartHandle {};

static uint32_t compute_remaining_bytes(uint32_t BufferSize, uint32_t Head, uint32_t Tail);
static void usart_tc_cb();

void log_init() {
    GlobalLogEvel = LOG_LEVEL_INFO;

    GlobalLogUartHandle = {uart_retrieve_instance(uart_instance UARTInstance)};
}

void log_setlevel(log_level level) {
    GlobalLogEvel = level;
}

void log_write(log_level Level, const char *fmt, ...) {
    if (Level > GlobalLogEvel)
    {
        return;
    }

    char LogLine[LOG_LINE_MAX_LEN] = {0};
    //TODO: cost of this snprintf.
    int RetFormat = snprintf(LogLine, sizeof(LogLine), "[%c]: ", GlobalLogEvelTag[Level]);
    if (RetFormat < 0) {
        return;
    }
    uint32_t NumBytesToWrite = (uint32_t) RetFormat;

    va_list args;
    va_start(args, fmt);
    RetFormat = vsnprintf(&LogLine[NumBytesToWrite], sizeof(LogLine) - (uint32_t)NumBytesToWrite, fmt, args);
    if (RetFormat < 0) {
        return;
    }
    NumBytesToWrite += RetFormat;
    va_end(args);
    NumBytesToWrite = min(NumBytesToWrite, sizeof(LogLine) - 1);

    const uint32_t BufferSize = sizeof(GlobalLogBuffer);
    uint32_t LogBufferHeadExclusive = 0;
    uint32_t NextHead = 0;
    do {
        LogBufferHeadExclusive = __LDREXW(&GlobalLogBufferHead);
        const uint32_t RemainingBytes = compute_remaining_bytes(BufferSize, LogBufferHeadExclusive, GlobalLogBufferTail);
        if (NumBytesToWrite > RemainingBytes) {
            __CLREX();
            return;
        }

        NextHead = LogBufferHeadExclusive + NumBytesToWrite;
    } while(__STREXW(NextHead, &GlobalLogBufferHead) != 0);

    const uint32_t HeadIdx = LogBufferHeadExclusive % BufferSize;
    const uint32_t NumBytesToWriteFirstCopy = min(BufferSize - HeadIdx, NumBytesToWrite);
    (void)memcpy(&GlobalLogBuffer[HeadIdx], LogLine, NumBytesToWriteFirstCopy);
    (void)memcpy(&GlobalLogBuffer[0], &LogLine[NumBytesToWriteFirstCopy], NumBytesToWrite - NumBytesToWriteFirstCopy);

    uint32_t RecordHead = 0;
    do {
        RecordHead = __LDREXW(&GlobalRecordsToBeCommitted.Head);
        //TODO: check about the total size and free objects.
    } while(__STREXW(RecordHead + 1, &GlobalRecordsToBeCommitted.Head) != 0);

    record_info RecordInfo = (record_info) {
        .StartIdx = LogBufferHeadExclusive,
        .EndIdx = NextHead,
        .State = record_state::ASSIGNED,
    };
    GlobalRecordsToBeCommitted.RecordInfo[RecordHead % LOG_RECORD_LEN] = RecordInfo;

    record_info RecordToTransmit = {0};
    bool PerformTransmission = false;
    do {
        if (__LDREXW(&GlobalTransmissionGoingOn)) {
            __CLREX();
            return;
        }
        RecordToTransmit = GlobalRecordsToBeCommitted.RecordInfo[GlobalRecordsToBeCommitted.Tail % LOG_RECORD_LEN];
        PerformTransmission = ((GlobalRecordsToBeCommitted.Head != GlobalRecordsToBeCommitted.Tail) && (RecordToTransmit.State == record_state::ASSIGNED));
    } while(__STREXW(PerformTransmission, &GlobalTransmissionGoingOn) != 0);

    if (PerformTransmission) {
        const uint32_t TailIdx = RecordToTransmit.StartIdx % BufferSize;

        const uint32_t NumBytesToTransmit = min(BufferSize - TailIdx, RecordToTransmit.EndIdx - RecordToTransmit.StartIdx);
        __DMB();

        //TODO: this can maybe be written without the specific stm32 stuff?
        if (HAL_UART_Transmit_DMA(&LOG_UART_HANDLE, (const uint8_t *)&GlobalLogBuffer[TailIdx], NumBytesToTransmit) == HAL_OK) {
            if ((BufferSize - TailIdx) < (RecordToTransmit.EndIdx - RecordToTransmit.StartIdx)) {
                GlobalRecordNotCompletelyTransmitted = true;
            }
        }
    }
}

static uint32_t compute_remaining_bytes(uint32_t BufferSize, uint32_t Head, uint32_t Tail) {
    return BufferSize - (Head - Tail);
}

//TODO: these 3 functions do not belong in here.
void DMA1_Channel4_IRQHandler(void) {
    HAL_DMA_IRQHandler(&GlobalHDMAUsart1TX);
}

void USART1_IRQHandler(void) {
    HAL_UART_IRQHandler(&LOG_UART_HANDLE);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
        usart_tc_cb();
    }
}

static void usart_tc_cb(void) {
    const u32 BufferSize = sizeof(GlobalLogBuffer);
    const record_info RecordInTransmission = GlobalRecordsToBeCommitted.RecordInfo[GlobalRecordsToBeCommitted.Tail];
    if (GlobalRecordNotCompletelyTransmitted) {
        GlobalLogBufferTail = RecordInTransmission.StartIdx + (BufferSize - (RecordInTransmission.StartIdx % BufferSize));
        if (HAL_UART_Transmit_DMA(&LOG_UART_HANDLE, (const uint8_t *)&GlobalLogBuffer[0], (RecordInTransmission.EndIdx % BufferSize)) == HAL_OK) {
            GlobalRecordNotCompletelyTransmitted = false;
        }
    } else {
        GlobalRecordsToBeCommitted.RecordInfo[GlobalRecordsToBeCommitted.Tail].State = record_state::EMPTY;
        GlobalLogBufferTail = RecordInTransmission.EndIdx;
        ++GlobalRecordsToBeCommitted.Tail;

        bool NewTransmission = false;
        record_info RecordToTransmit = {0};
        do {
            (void)__LDREXW(&GlobalTransmissionGoingOn);
            RecordToTransmit = GlobalRecordsToBeCommitted.RecordInfo[GlobalRecordsToBeCommitted.Tail % LOG_RECORD_LEN];
            NewTransmission = (GlobalRecordsToBeCommitted.Tail != GlobalRecordsToBeCommitted.Head) && (RecordToTransmit.State == record_state::ASSIGNED);
        } while(__STREXW(NewTransmission, &GlobalTransmissionGoingOn) != 0);

        if (NewTransmission) {
            const uint32_t TailIdx = RecordToTransmit.StartIdx % BufferSize;

            const uint32_t NumBytesToTransmit = min(BufferSize - TailIdx, RecordToTransmit.EndIdx - RecordToTransmit.StartIdx);
            __DMB();
            if (HAL_UART_Transmit_DMA(&LOG_UART_HANDLE, (const uint8_t *)&GlobalLogBuffer[TailIdx], (uint16_t) NumBytesToTransmit) == HAL_OK) {
                if ((BufferSize - TailIdx) < (RecordToTransmit.EndIdx - RecordToTransmit.StartIdx)) {
                    GlobalRecordNotCompletelyTransmitted = true;
                }
            }
        }
    }
}

} // namespace coco

