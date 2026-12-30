#pragma once

#include "Types.hpp"

namespace nngx { class Uniform; }

// 0xc bytes, as far as is known
class nngx::Uniform
{
public:
    s32 mLocation; // 0
    s32 mNameOffset; // 4
    s32 mInfo; // 8
};
