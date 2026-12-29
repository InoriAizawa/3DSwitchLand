#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }

// The 1UP mark over the player's head when the number of lives goes up.
// 0x34 bytes
class GameOneUp : public al::LayoutActor
{
public:
    GameOneUp(const char* name, const al::LayoutInitInfo& info); // 003201F4
    virtual void appearAt(const sead::Vector3f& worldPos); // 00320088 v28
    void exeAppear(); // 003200EC

    s32 mPlayerLeftNum; // 30
};
