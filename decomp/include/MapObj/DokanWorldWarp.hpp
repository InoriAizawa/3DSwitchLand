#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/IUseGoal.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DokanGuide;
class DokanWorldWarpNrvEnd;
class DokanWorldWarpNrvWait;
class PlayerBindPuppet;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The pipe that leads to another world: the player crouches on it, goes to its middle and down.
// 0xbc bytes
class DokanWorldWarp : public al::MapObjActor, public IUseGoal
{
public:
    DokanWorldWarp(const sead::SafeString& name); // 0014AB98
    virtual void init(const al::ActorInitInfo& info); // 0014A970 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0014A870 v34
    virtual void control(); // 0014AA0C v4C
    virtual bool isCaught(); // 00327B2C v60
    virtual bool isShowClear(); // v64
    virtual bool isDemoEnd(); // 00327B20 v68

    PlayerBindPuppet* mPuppet; // 64
    DokanGuide* mDokanGuide; // 68
    sead::Quatf mStartQuat; // 6C
    sead::Quatf mEndQuat; // 7C
    sead::Vector3f mStartTrans; // 8C
    sead::Vector3f mEndTrans; // 98
    sead::Vector3f mDokanTrans; // A4
    s32 mFloorTouchTimer; // B0
    s32 mGuideTimer; // B4
    bool mIsCaught; // B8
    u8 unkB9[0x3];
};

extern DokanWorldWarpNrvWait sDokanWorldWarpNrvWait;
extern DokanWorldWarpNrvEnd sDokanWorldWarpNrvEnd;
