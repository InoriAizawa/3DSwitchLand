#pragma once

#include "System/Heap.hpp"

namespace sead { class PrimitiveRendererDisposer; }

// 0x10 bytes, as far as is known
class sead::PrimitiveRendererDisposer : public sead::IDisposer
{
public:
    ~PrimitiveRendererDisposer(); // 002DF810

};
