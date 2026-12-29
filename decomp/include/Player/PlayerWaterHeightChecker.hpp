#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x18 bytes
class PlayerWaterHeightChecker
{
public:
    PlayerWaterHeightChecker(); // 001B4DE0
    virtual bool isFoundSurface(); // 0032E770 v00
    virtual f32 getHeight(); // 0032E778 v04
    void update(const sead::Vector3f& position, const sead::Vector3f& upVec); // 001B4D84

    bool mIsFoundSurface; // 4
    u8 unk5[0x3];
    sead::Vector3f mSurfacePos; // 8
    f32 mHeight; // 14
};
