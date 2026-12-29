#pragma once

#include "Types.hpp"

namespace nngx { class VertexAttributeArray; }

// Where the values of one vertex attribute come from, as glVertexAttribPointer sets it.
// 0x18 bytes, as far as is known
class nngx::VertexAttributeArray
{
public:
    u32 mPointer; // 0
    s32 mComponentNum; // 4
    s32 mType; // 8
    s32 mStride; // C
    s32 mBuffer; // 10
    u8 unk14[0x1];
    bool mIsEnabled; // 15
    u8 unk16[0x2];
};
