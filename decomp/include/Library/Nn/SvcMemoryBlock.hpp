#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0010C574;
namespace nn { class Handle; }

// 0x4 bytes, as far as is known
struct S_0010C574
{
    s32 unk0; // 0
};

namespace nn { namespace svc { s32 CreateMemoryBlock(nn::Handle* a1, u32 a2, u32 a3, u32 a4, u32 a5); } } // 0010C574
