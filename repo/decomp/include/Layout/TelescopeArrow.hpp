#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }

// The arrow over a target of the telescope; its place goes from near to far with the angle of the camera.
// 0x40 bytes
class TelescopeArrow : public al::LayoutActor
{
public:
    TelescopeArrow(const char* name, const al::LayoutInitInfo& info, s32 type); // 00154C68
    void updatePos(const sead::Vector3f& targetPos); // 00154A84

    f32 mOffsetX; // 30
    f32 mOffsetY; // 34
    f32 mNearOffsetZ; // 38
    f32 mFarOffsetZ; // 3C
};
