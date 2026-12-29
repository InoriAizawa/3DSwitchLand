#pragma once

#include "Types.hpp"

// 0xc bytes, as far as is known
class StartEventDoorInfo
{
public:
    const char* mObjectName; // 0
    s32 mOpenStep; // 4
    u8 unk8[0x4];
};
