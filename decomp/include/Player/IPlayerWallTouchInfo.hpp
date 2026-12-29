#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x4 bytes, as far as is known
class IPlayerWallTouchInfo
{
public:
    virtual s32 vf00() { return 0; } // v00
    virtual bool isTouched() = 0; // v04
    virtual s32 vf08() { return 0; } // v08
    virtual sead::Vector3f& getWallNormal() = 0; // v0C
    virtual sead::Vector3f& getFirstPosition() = 0; // v10
    virtual s32 vf14() { return 0; } // v14

};
