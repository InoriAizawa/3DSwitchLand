#pragma once

#include "Library/Area/AreaShapeTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class AreaShapeCylinder; }

// An area shaped like a cylinder: 500 units around the middle and 500 high before scaling.
// 0x14 bytes
class al::AreaShapeCylinder : public al::AreaShape
{
public:
    AreaShapeCylinder(); // 001D32B0
    virtual bool isInVolume(const sead::Vector3f& position); // 003341F0 v00
    virtual bool checkArrowCollision(sead::Vector3f* hitPos, const sead::Vector3f& start, const sead::Vector3f& end); // 00334274 v08
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

};
