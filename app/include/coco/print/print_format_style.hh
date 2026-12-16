#pragma once

struct format_arg {
    enum class tag {
        INT_TYPE,
    };

    tag Tag {};

    union {
        int IntValue {};
    };
};

inline format_arg make_format_arg(int Value) {
    return {
        .Tag{format_arg::tag::INT_TYPE},
        {
            .IntValue {Value},
        }
    };
}

inline void _process_format(const char* Format, char* ProcessedString, int SizeProcessedString, const format_arg* Args, int NumArgs) {
    int FormatIdx {0};
    int CurrentProcessedStringIdx {0};
    int ArgIdx {0};

    while(Format[FormatIdx] != '\0') {
        COCO_ASSERT(CurrentProcessedStringIdx < SizeProcessedString);

        const char CurrentChar {Format[FormatIdx]};
        const char NextChar {Format[FormatIdx + 1]};

        if ((CurrentChar == '%') && (NextChar != '\0')) {
            switch (NextChar) {
                case 'd': {
                    const format_arg CurrentArg {Args[ArgIdx]};
                    COCO_ASSERT(CurrentArg.Tag == format_arg::tag::INT_TYPE);
                    ++ArgIdx;

                    constexpr int MaxIntNumbers {11};
                    char ValueString[MaxIntNumbers] {};
                    const int NumDigits {convert_value_to_string(ValueString, sizeof(ValueString), CurrentArg.IntValue)};

                    for (int NumberStringIdx = (NumDigits - 1); NumberStringIdx >= 0; --NumberStringIdx) {
                        ProcessedString[CurrentProcessedStringIdx] = ValueString[NumberStringIdx];
                        ++CurrentProcessedStringIdx;
                    }

                    FormatIdx += 2;
                } break;
            }
        }

        ProcessedString[CurrentProcessedStringIdx] = Format[FormatIdx];
        ++FormatIdx;
        ++CurrentProcessedStringIdx;
    }
}

template<typename... types>
inline void print_cpp_erased_style(const char* Format, types... Args) {
    format_arg ArgArray[] {make_format_arg(Args)...};
    volatile char ProcessedString[100] {};
    _process_format(Format, ProcessedString, sizeof(ProcessedString), ArgArray, sizeof...(Args));
}

template<typename... types>
inline void snprint_cpp_erased_style(char* ProcessedString, int SizeProcessedString, const char* Format, types... Args) {
    format_arg ArgArray[] {make_format_arg(Args)...};
    _process_format(Format, ProcessedString, SizeProcessedString, ArgArray, sizeof...(Args));
}

