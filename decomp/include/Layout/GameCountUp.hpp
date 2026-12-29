#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }

// A number that pops up at a place in the world, such as that of a coin just collected.
// 0x40 bytes
class GameCountUp : public al::LayoutActor
{
public:
    GameCountUp(const al::LayoutInitInfo& info); // 00273B3C
    virtual void start(s32 count, const sead::Vector3f& position, bool isFixed, f32 offsetY); // 0012B870 v28
    virtual void setCount(s32 count) {} // v2C
    virtual f32 getOffsetZ() { return 0.0f; } // v30

    sead::Vector3f mPosition; // 30
    bool mIsFixed; // 3C
    u8 unk3D[0x3];
};
