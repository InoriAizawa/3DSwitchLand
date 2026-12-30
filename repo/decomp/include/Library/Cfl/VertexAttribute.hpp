#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace cfl { class VertexAttribute; }

// With the offset -1, all vertices have the same value.
// 0x14 bytes, as far as is known
class cfl::VertexAttribute
{
public:
    s32 mSize; // 0
    s32 mOffset; // 4
    sead::Vector3f mValue; // 8
};
