#pragma once

#include "Types.hpp"

namespace nngx { class VertexAttribute; }

// 0xc bytes, as far as is known
class nngx::VertexAttribute
{
public:
    s32 mType; // 0
    s32 mRegister; // 4
    s32 mNameOffset; // 8
};
