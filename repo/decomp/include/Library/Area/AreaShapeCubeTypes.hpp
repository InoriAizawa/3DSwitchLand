#pragma once

#include "Library/Area/AreaShapeTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class AreaShapeCube; }

// A box of 1000 units on each side before its matrix and scale; its base is at its bottom or in its middle.
// 0x18 bytes
class al::AreaShapeCube : public al::AreaShape
{
public:
    AreaShapeCube(bool isBottomBase); // 001C50E4
    virtual bool isInVolume(const sead::Vector3f& position); // 00330860 v00
    virtual bool checkArrowCollision(sead::Vector3f* hitPos, const sead::Vector3f& start, const sead::Vector3f& end); // 00330914 v08
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

    bool mIsBottomBase; // 14
    u8 unk15[0x3];
};
