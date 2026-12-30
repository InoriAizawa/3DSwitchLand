#pragma once

#include "Types.hpp"

namespace nngx { class AttributeBinding; }

// 0xc bytes, as far as is known
class nngx::AttributeBinding
{
public:
    const char* mName; // 0
    s32 mLocation; // 4
    nngx::AttributeBinding* mNext; // 8
};
