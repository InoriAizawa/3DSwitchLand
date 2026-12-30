#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BubbleNrvBlowDown;
class BubbleNrvDelay;
class BubbleNrvJump;
class BubbleNrvStandBy;
class BubbleNrvStop;
class BubbleNrvWaitUnderLava;
class EnemyStateBlowDown;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A Podoboo: a fireball that jumps straight up out of the lava and falls back. Switch A starts it, switch B stops it.
// 0x94 bytes
class Bubble : public al::MapObjActor
{
public:
    Bubble(const sead::SafeString& name); // 00303504
    virtual void init(const al::ActorInitInfo& info); // 00303244 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 003031C8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00303128 v34

    s32 mDelayStep; // 60
    s32 mWaitStep; // 64
    s32 mJumpStep; // 68
    f32 mJumpHeight; // 6C
    f32 mGravity; // 70
    sead::Vector3f mInitTrans; // 74
    sead::Quatf mInitQuat; // 80
    EnemyStateBlowDown* mStateBlowDown; // 90
};

extern BubbleNrvStandBy sBubbleNrvStandBy;
extern BubbleNrvDelay sBubbleNrvDelay;
extern BubbleNrvWaitUnderLava sBubbleNrvWaitUnderLava;
extern BubbleNrvJump sBubbleNrvJump;
extern BubbleNrvBlowDown sBubbleNrvBlowDown;
extern BubbleNrvStop sBubbleNrvStop;
extern sead::Vector3f sBubbleCoinOffset;
