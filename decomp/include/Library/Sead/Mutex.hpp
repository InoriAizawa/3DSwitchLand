#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0010C590;
namespace nn { class Handle; }

// 0x4 bytes, as far as is known
struct S_0010C590
{
    s32 unk0; // 0
};

namespace nn { namespace svc { s32 CreateMutex(nn::Handle* a1, bool a2); } } // 0010C590
