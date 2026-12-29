#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x10 bytes, as far as is known
class RailPointQueue
{
public:
    sead::Vector3f* mPoints; // 0
    s32 mCapacity; // 4
    s32 mFirst; // 8
    s32 mNum; // C
};
