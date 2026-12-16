#pragma once

#include "coco/assert.h"
#include "coco/types.hh"
#include "console/console.hh"
#include "console/console_concept.hh"

#include <concepts>
#include <type_traits>

namespace coco {

namespace impl {

void print(const char* String, int StringSize);

//This is needed because with the recursive path, gcc does not optimize the division.
inline uint divide_by_10(uint Value) {
    return static_cast<uint>((static_cast<u64>(Value) * 0xCCCCCCCDull) >> 35);
}

template<typename type>
int convert_unsigned(char* ValueString, int StringSize, type Value) {
    if (Value < 10) {
        COCO_ASSERT(StringSize >= 1);
        ValueString[0] = '0' + Value;
        return 1;
    }

    const uint Quotient {impl::divide_by_10(Value)};
    const uint Digit {Value - (Quotient * 10)};

    int MyIndex {convert_unsigned(ValueString, StringSize, Quotient)};
    COCO_ASSERT(MyIndex < StringSize);
    ValueString[MyIndex] = '0' + Digit;
    return MyIndex + 1;
}

template<typename type>
inline int convert_signed(char* ValueString, int StringSize, type Value) {
    int StringIdx {0};

    if (Value >= 0) {
        return convert_unsigned(ValueString, StringSize, static_cast<uint>(Value));
    }

    COCO_ASSERT(StringSize >= 2);
    ValueString[StringIdx] = '-';
    ++StringIdx;
    return convert_unsigned(&ValueString[StringIdx], StringSize - StringIdx, 0 - static_cast<uint>(Value)) + StringIdx;
}

int format_integer(char* ValueString, int StringSize, std::integral auto Value) {
    static_assert(sizeof(Value) <= sizeof(uint));
    if constexpr (std::signed_integral<decltype(Value)>) {
        return convert_signed(ValueString, StringSize, Value);
    } else {
        return convert_unsigned(ValueString, StringSize, Value);
    }
}


inline int process(const char* Format, int FormatIdx, char* ProcessedString, int ProcessedStringSize, int CurrentIdx) {
    while(Format[FormatIdx] != '\0') {
        COCO_ASSERT(CurrentIdx < ProcessedStringSize);

        ProcessedString[CurrentIdx] = Format[FormatIdx];
        CurrentIdx++;
        FormatIdx++;
    }

    //TODO: should I copy the 0 char in here?

    return CurrentIdx;
}

template<typename first, typename... types>
int process(const char* Format, int FormatIdx, char* ProcessedString, int ProcessedStringSize, int CurrentIdx, first First, types... Rest) {
    while(Format[FormatIdx] != '\0') {
        COCO_ASSERT(CurrentIdx < ProcessedStringSize);

        const char CurrentFormatChar {Format[FormatIdx]};
        const char NextFormatChar {Format[FormatIdx + 1]};

        if (CurrentFormatChar == '%' && NextFormatChar != '\0') {
            switch (NextFormatChar) {
                case 'd': {
                    const int NumDigits {impl::format_integer(&ProcessedString[CurrentIdx], ProcessedStringSize - CurrentIdx, First)};
                    CurrentIdx += NumDigits;
                    return process(Format, FormatIdx + 2, ProcessedString, ProcessedStringSize, CurrentIdx, Rest...);
                } break;
            }
        }

        ProcessedString[CurrentIdx] = CurrentFormatChar;
        CurrentIdx++;
        FormatIdx++;
    }

    return CurrentIdx;
}

void _concept_print(const u8* String, int StringLen);

} // namespace impl

void print_register_console(console* Console);

void print_register_console_concept(console_concept auto* Console);

template<typename... types>
void print(const char* Format, types... Args) {
    char ProcessedString[100] {};
    const int StringLen {impl::process(Format, 0, ProcessedString, sizeof(ProcessedString), 0, Args...)};
    impl::print(ProcessedString, StringLen);
}

template<typename... types>
void snprint(char* ProcessedString, int ProcessedStringSize, const char* Format, types... Args) {
    impl::process(Format, 0, ProcessedString, ProcessedStringSize, 0, Args...);
}

template<typename... types>
void concept_print(console_concept auto* Console, const char* Format, types... Args) {
    char ProcessedString[100] {};
    const int StringLen {impl::process(Format, 0, ProcessedString, sizeof(ProcessedString), 0, Args...)};
    write(Console, reinterpret_cast<const u8*>(ProcessedString), StringLen);
}

template<typename... types>
void concept_print2(const char* Format, types... Args) {
    char ProcessedString[100] {};
    const int StringLen {impl::process(Format, 0, ProcessedString, sizeof(ProcessedString), 0, Args...)};
    impl::_concept_print(reinterpret_cast<const u8*>(ProcessedString), StringLen);
}

} // namespace coco
