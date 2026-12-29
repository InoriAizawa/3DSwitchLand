#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }

// Darkens the screen but for a round hole that follows the player.
// 0x48 bytes
class Spotlight : public al::LayoutActor
{
public:
    Spotlight(const char* name, const al::LayoutInitInfo& info); // 003233FC
    virtual void appear(); // 003232AC v04
    void updatePos(bool isInterpolate); // 002172F8
    bool tryEnd(); // 00323364
    void startAppear(); // 003233A8
    void setScalePercent(f32 percent); // 003233B4
    void hide(); // 003233D4
    void setTransparency(s32 percent); // 00323290

    sead::Vector3f mPlayerPos; // 30
    f32 mScale; // 3C
    f32 mTransparency; // 40
    bool mIsNoAnim; // 44
    u8 unk45[0x3];
};
