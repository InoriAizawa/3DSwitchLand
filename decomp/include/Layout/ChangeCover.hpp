#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }

// Covers the screen around the player when the scene changes.
// 0x40 bytes
class ChangeCover : public al::LayoutActor
{
public:
    ChangeCover(const char* name, const al::LayoutInitInfo& info); // 0012A9BC
    virtual void appear(); // 0012A91C v04
    bool tryEnd(); // 0012A964
    void setScalePercent(f32 percent); // 0012A9A8
    void updatePos(bool isInterpolate); // 00213F38

    sead::Vector3f mPlayerPos; // 30
    f32 mScale; // 3C
};
