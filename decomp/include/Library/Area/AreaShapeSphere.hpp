#pragma once

#include "Library/Area/AreaShapeTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class AreaShapeSphere; }

// A ball with a radius of 500 units before its matrix and scale.
// 0x14 bytes
class al::AreaShapeSphere : public al::AreaShape
{
public:
    AreaShapeSphere(); // 001C5104
    virtual bool isInVolume(const sead::Vector3f& position); // 003311D0 v00
    virtual bool checkArrowCollision(sead::Vector3f* hitPos, const sead::Vector3f& start, const sead::Vector3f& end); // 0033122C v08
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

};
