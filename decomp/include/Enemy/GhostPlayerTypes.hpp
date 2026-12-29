#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CoinCharger;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A ghost that repeats what the player did 30 steps ago.
// 0x7c bytes
class GhostPlayer : public al::MapObjActor
{
public:
    GhostPlayer(const sead::SafeString& name); // 0012CBE0
    virtual void init(const al::ActorInitInfo& info); // 0012C6EC v04
    virtual void kill(); // 0012C824 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0012C3C0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012C34C v34
    virtual void control(); // 0012C83C v4C

    CoinCharger* mCoinCharger; // 60
    bool mIsRecordHidden; // 64
    bool mIsOutsideArea; // 65
    bool mIsRecorded; // 66
    bool mIsActive; // 67
    bool mIsStopped; // 68
    bool mIsHide; // 69
    bool mIsBig; // 6A
    bool mIsNeedResetPosition; // 6B
    bool mIsGoalDeath; // 6C
    u8 unk6D[0x3];
    s32 mReviveTimer; // 70
    s32 mStopTimer; // 74
    s32 mRestartTimer; // 78
};
