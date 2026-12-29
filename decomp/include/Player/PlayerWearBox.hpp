#pragma once

#include "Types.hpp"

class PlayerBlockRemoveInfo;
namespace al { class HitSensor; }

// The box on the player's head: kind 0 is the propeller block, 1 the coin box.
// 0x1c bytes
class PlayerWearBox
{
public:
    PlayerWearBox(); // 001A82F4
    virtual bool isWearKind(const s32& kind); // 0032E3D8 v00
    virtual bool isWear(); // 0032E3F0 v04
    virtual void enableWear(); // 001A82A8 v08
    virtual void disableWear(); // 001A82B4 v0C
    virtual bool isEnableWear(); // 0032E400 v10
    bool wear(const s32& kind, al::HitSensor* boxSensor); // 001A82C0
    void remove(const s32& kind, bool isAtGoal, bool isBlowLow); // 00225BD8

    u32 mWearFlags; // 4
    bool mIsEnableWear; // 8
    u8 unk9[0x3];
    al::HitSensor* mPlayerSensor; // C
    al::HitSensor** mBoxSensors; // 10
    PlayerBlockRemoveInfo* mRemoveInfo; // 14
    bool mIsRemoving; // 18
    u8 unk19[0x3];
};
