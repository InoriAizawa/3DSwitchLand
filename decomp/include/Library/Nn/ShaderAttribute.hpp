#pragma once

#include "Types.hpp"

namespace nngx { class ShaderAttribute; }

// 0x8 bytes, as far as is known
class nngx::ShaderAttribute
{
public:
    s32 mType; // 0
    s32 mNameOffset; // 4
};
