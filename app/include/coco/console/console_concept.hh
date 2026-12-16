#pragma once

#include <concepts>
#include <cstddef>
#include <string_view>

namespace coco {

template <typename T>
concept console_concept = requires(T* t, const u8* Buffer, int BufferSize) {
    { write(t, Buffer, BufferSize) } -> std::convertible_to<int>;
};

} // namespace coco

