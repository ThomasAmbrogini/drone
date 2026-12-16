// @file    terminal.c
#include "terminal.h"

#include "app_config.h"
#include "command.h"
#include "log.h"
#include "usart.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define RX_RING_LEN 64U

#define MAX_NAME_LEN 128
#define MAX_FUNCTION_NUM 10

#define ASCII_ESC   '\033'
#define ASCII_ESC_STR "\033"

#define ASCII_DEL   0x7FU
#define ASCII_BS    0x08U

#define ASCII_LF '\n'
#define ASCII_CR '\r'

#define CSI_CHAR_1 ASCII_ESC
#define CSI_CHAR_2 '['

typedef enum {
    STATE_DEFAULT,

    STATE_ESCAPE_SEQUENCE,
    STATE_CSI_SEQUENCE,
} terminal_process_state;

typedef enum {
    CSI_STATE_START,
    CSI_STATE_NUMBER,
} csi_sequence_state;

typedef enum {
    CSI_SEQUENCE_NOT_COMPLETED,

    CSI_SEQUENCE_ARROW_KEY_UP,
    CSI_SEQUENCE_ARROW_KEY_LEFT,
    CSI_SEQUENCE_ARROW_KEY_RIGHT,
    CSI_SEQUENCE_ARROW_KEY_DOWN,

    CSI_SEQUENCE_ERROR,
} csi_sequence;

typedef struct function_table {
    char Name[MAX_NAME_LEN];
    callback_type Function;
} function_table;

static volatile uint8_t GlobalRxRing[RX_RING_LEN] = {0};
static int GlobalTail = 0;

static terminal_process_state GlobalTerminalProcessState = STATE_DEFAULT;
static csi_sequence_state GlobalCSISequenceState = CSI_STATE_START;

static DMA_HandleTypeDef hdma0 = {0};

static const char* ARROW_RIGHT_ESCAPE_CODE = ASCII_ESC_STR "[C";
static const char* ARROW_LEFT_ESCAPE_CODE = ASCII_ESC_STR "[D";

static char GlobalLineBuffer[1024] = {0};
static int GlobalLineBufferLen = 0;

static int GlobalCurrentCursorPosition = 0;
static int GlobalLimitCursorPosition = 0;

static function_table GlobalFunctionTable[MAX_FUNCTION_NUM] = {0};
static int GlobalRegisteredFunctionsNum = 0;

static csi_sequence process_csi_sequence(char Character);
static bool check_cursor_position(int NewCursorPosition);
static void check_line_buffer(void);
static void serial_send_back(const char* data, int data_size);

void terminal_init(void) {
    __HAL_RCC_DMA1_CLK_ENABLE();

    hdma0 = (DMA_HandleTypeDef) {
        .Instance = DMA1_Channel5,
        .Init = {
            .Direction = DMA_PERIPH_TO_MEMORY,
            .PeriphInc = DMA_PINC_DISABLE,
            .MemInc = DMA_MINC_ENABLE,
            .PeriphDataAlignment = DMA_PDATAALIGN_BYTE,
            .MemDataAlignment = DMA_MDATAALIGN_BYTE,
            .Mode = DMA_CIRCULAR,
            .Priority = DMA_PRIORITY_MEDIUM,
        },
    };

    if (HAL_DMA_Init(&hdma0) != HAL_OK)
    {
        //TODO: log the error.
    }

    if (HAL_DMA_Start(&hdma0, (uintptr_t) &LOG_UART_HANDLE.Instance->RDR, (uintptr_t) GlobalRxRing, RX_RING_LEN) != HAL_OK)
    {
        //TODO: log the error.
    }

    ATOMIC_SET_BIT(LOG_UART_HANDLE.Instance->CR3, USART_CR3_DMAR);
}

void process_character(char Character) {
    switch(GlobalTerminalProcessState) {
        case STATE_DEFAULT: {
            switch(Character) {
                case ASCII_BS:
                case ASCII_DEL: {
                    if (GlobalCurrentCursorPosition > 0) {
                        serial_send_back(ARROW_LEFT_ESCAPE_CODE, strlen(ARROW_LEFT_ESCAPE_CODE));
                        for (int i = GlobalCurrentCursorPosition; i < GlobalLineBufferLen; ++i) {
                            GlobalLineBuffer[i - 1] = GlobalLineBuffer[i];
                            serial_send_back(&GlobalLineBuffer[i - 1], 1);
                        }
                        serial_send_back(ARROW_RIGHT_ESCAPE_CODE, strlen(ARROW_RIGHT_ESCAPE_CODE));

                        --GlobalLineBufferLen;
                        --GlobalCurrentCursorPosition;
                        --GlobalLimitCursorPosition;
                        const char buffer[] = {'\b', ' ', '\b'};
                        serial_send_back(buffer, sizeof(buffer));

                        for (int i = 0; i < (GlobalLineBufferLen - GlobalCurrentCursorPosition); ++i) {
                            serial_send_back(ARROW_LEFT_ESCAPE_CODE, strlen(ARROW_LEFT_ESCAPE_CODE));
                        }
                    }

                    return;
                }

                case ASCII_ESC: {
                    //TODO: handle the case where the escape is the actual character to be used.
                    GlobalTerminalProcessState = STATE_ESCAPE_SEQUENCE;
                    return;
                }

                case ASCII_LF:
                case ASCII_CR: {
                    GlobalCurrentCursorPosition = 0;
                    GlobalLimitCursorPosition = 0;

                    check_line_buffer();

                    const char NewLine[] = "\r\n";
                    serial_send_back(NewLine, 2);
                    serial_send_back(GlobalLineBuffer, GlobalLineBufferLen);
                    serial_send_back(NewLine, 2);
                    GlobalLineBufferLen = 0;
                    return;
                }

                default: {
                    for (int i = GlobalLimitCursorPosition; i > GlobalCurrentCursorPosition; --i) {
                        GlobalLineBuffer[i] = GlobalLineBuffer[i - 1];
                    }

                    const int InitialDiffCursorLimit = GlobalLimitCursorPosition - GlobalCurrentCursorPosition;

                    GlobalLineBuffer[GlobalCurrentCursorPosition] = Character;
                    ++GlobalLineBufferLen;
                    ++GlobalLimitCursorPosition;

                    serial_send_back(&GlobalLineBuffer[GlobalCurrentCursorPosition], GlobalLineBufferLen - GlobalCurrentCursorPosition);

                    for (int i = 0; i < InitialDiffCursorLimit; ++i) {
                        serial_send_back(ARROW_LEFT_ESCAPE_CODE, strlen(ARROW_LEFT_ESCAPE_CODE));
                    }

                    ++GlobalCurrentCursorPosition;

                    return;
                }
            }
            return;
        }

        case STATE_ESCAPE_SEQUENCE: {
            switch(Character) {
                case CSI_CHAR_2: {
                    GlobalTerminalProcessState = STATE_CSI_SEQUENCE;
                    return;
                }
            }
            return;
        }

        case STATE_CSI_SEQUENCE: {
            csi_sequence CSISequence = process_csi_sequence(Character);
            switch(CSISequence) {
                case CSI_SEQUENCE_ARROW_KEY_UP: {
                    //TODO: history of commands?
                    break;
                }

                case CSI_SEQUENCE_ARROW_KEY_LEFT: {
                    if (check_cursor_position(GlobalCurrentCursorPosition - 1)) {
                        GlobalCurrentCursorPosition = GlobalCurrentCursorPosition - 1;
                        serial_send_back(ARROW_LEFT_ESCAPE_CODE, strlen(ARROW_LEFT_ESCAPE_CODE));
                    }
                    break;
                }

                case CSI_SEQUENCE_ARROW_KEY_RIGHT: {
                    if (check_cursor_position(GlobalCurrentCursorPosition + 1)) {
                        GlobalCurrentCursorPosition = GlobalCurrentCursorPosition + 1;
                        serial_send_back(ARROW_RIGHT_ESCAPE_CODE, strlen(ARROW_RIGHT_ESCAPE_CODE));
                    }
                    break;
                }

                case CSI_SEQUENCE_ARROW_KEY_DOWN: {
                    //TODO: history of commands?
                    break;
                }

                case CSI_SEQUENCE_ERROR: {
                    //TODO: what to do in here?
                    break;
                }

                case CSI_SEQUENCE_NOT_COMPLETED: {
                    //TODO: what to do in here?
                    break;
                }
            }

            if (CSISequence != CSI_SEQUENCE_NOT_COMPLETED) {
                GlobalTerminalProcessState = STATE_DEFAULT;
            }

            return;
        }
    }
}

static csi_sequence process_csi_sequence(char Character) {
    switch(GlobalCSISequenceState) {
        case CSI_STATE_START: {
            switch(Character) {
                case 'A': {
                    return CSI_SEQUENCE_ARROW_KEY_UP;
                }
                case 'B': {
                    return CSI_SEQUENCE_ARROW_KEY_DOWN;
                }
                case 'C': {
                    return CSI_SEQUENCE_ARROW_KEY_RIGHT;
                }
                case 'D': {
                    return CSI_SEQUENCE_ARROW_KEY_LEFT;
                }

                default: {
                    return CSI_SEQUENCE_ERROR;
                }
            }
            return CSI_SEQUENCE_ERROR;
        }

        case CSI_STATE_NUMBER: {
        }
    }

    return CSI_SEQUENCE_ERROR;
}

void terminal_task(void) {
    const int RemainingReads = __HAL_DMA_GET_COUNTER(&hdma0);
    const int Head = (RX_RING_LEN - RemainingReads) % RX_RING_LEN;

    while (GlobalTail != Head) {
        const char CurrentChar = GlobalRxRing[GlobalTail];

        process_character(CurrentChar);

        GlobalTail = (GlobalTail + 1) % RX_RING_LEN;
    }
}

int terminal_add(const char* FunctionName, callback_type Function) {
    if (GlobalRegisteredFunctionsNum < MAX_FUNCTION_NUM) {
        strncpy(GlobalFunctionTable[GlobalRegisteredFunctionsNum].Name, FunctionName, sizeof(GlobalFunctionTable[GlobalRegisteredFunctionsNum].Name));
        GlobalFunctionTable[GlobalRegisteredFunctionsNum].Function = Function;
        ++GlobalRegisteredFunctionsNum;
        return 0;
    }

    return -1;
}

static bool check_cursor_position(int NewCursorPosition) {
    if ((NewCursorPosition < 0) || (NewCursorPosition > GlobalLimitCursorPosition)) {
        return false;
    }

    return true;
}

static void check_line_buffer(void) {
    for (int i = 0; i < GlobalRegisteredFunctionsNum; ++i) {
        if (strncmp(GlobalLineBuffer, GlobalFunctionTable[i].Name, GlobalLineBufferLen) == 0) {
            GlobalFunctionTable[i].Function(NULL);
        }
    }
}

static void serial_send_back(const char* data, int data_size) {
    HAL_UART_Transmit(&LOG_UART_HANDLE, (const uint8_t *)data, data_size, 10);
}

