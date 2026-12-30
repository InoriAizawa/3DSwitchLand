#pragma once

#include "Math/Vector.hpp"

// 0x1c bytes, as far as is known
class BrosMovePoint
{
public:
    sead::Vector3f mTrans; // 0
    sead::Quatf mQuat; // C
};
