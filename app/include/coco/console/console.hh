#pragma once

#include "coco/types.hh"

namespace coco {

class console {
public:
    virtual void write(const char* Buffer, int Size) = 0;
    virtual int read(char* Buffer, int Size) = 0;
};

} // namespace coco
