#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// What the player looked like in one step.
// 0x24 bytes, as far as is known
class GhostPlayerFrame
{
public:
    GhostPlayerFrame(); // 0018D3F8

    sead::Vector3f mTrans; // 0
    sead::Vector3f mRotate; // C
    f32 mAnimFrame; // 18
    const char* mActionName; // 1C
    bool mIsHidden; // 20
    u8 unk21[0x3];
};
