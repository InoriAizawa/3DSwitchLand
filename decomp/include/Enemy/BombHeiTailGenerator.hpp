#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BombHeiTailTargetQueue;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// Throws out bombs with tails at an interval, at its child objects in turn or straight down.
// 0x80 bytes
class BombHeiTailGenerator : public al::MapObjActor
{
public:
    BombHeiTailGenerator(const sead::SafeString& name); // 00193C24
    virtual void init(const al::ActorInitInfo& info); // 00193568 v04
    void appearCoin(al::LiveActor* bomb); // 00193530
    void onSwitchOff(); // 00193A28
    void onSwitchOn(); // 00193A34
    void exeGenerate(); // 00193A6C

    al::LiveActorGroup* mBombs; // 60
    u8 unk64[0x4];
    s32 mInterval; // 68
    f32 mLaunchSpeed; // 6C
    s32 mBombLifeTime; // 70
    BombHeiTailTargetQueue* mTargets; // 74
    s32 mTargetIndex; // 78
    s32 mCoinNum; // 7C
};
