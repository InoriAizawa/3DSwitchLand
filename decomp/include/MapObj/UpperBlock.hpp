#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class SnowCover;
class UpperBlockNrvReaction;
class UpperBlockNrvWait;
class VisibleSwitchMapPartsNrvAppear;
class VisibleSwitchMapPartsNrvDisappear;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0xa4 bytes
class UpperBlock : public al::MapObjActor
{
public:
    UpperBlock(const sead::SafeString& a1); // 00127B10
    virtual void init(const al::ActorInitInfo& info); // 00127860 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001277A8 v34
    void exeReaction(); // 001279DC

    sead::Vector3f mStartTrans; // 60
    s32 mTailAttackTimer; // 6C
    SnowCover* mSnowCover; // 70
    sead::Matrix34f mSnowCoverMtx; // 74
};

extern UpperBlockNrvWait sUpperBlockNrvWait;
extern UpperBlockNrvReaction sUpperBlockNrvReaction;
extern VisibleSwitchMapPartsNrvAppear sVisibleSwitchMapPartsNrvAppear;
extern VisibleSwitchMapPartsNrvDisappear sVisibleSwitchMapPartsNrvDisappear;
