#pragma once

#include "Types.hpp"

namespace sead { class LogicalFrameBuffer; }

// 0x4 bytes, as far as is known
class sead::LogicalFrameBuffer
{
public:
    virtual s32 vf00();
};
