#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class SamboBody;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// The head on top of a tower of cactus parts: it moves along a rail and comes down when parts below it are knocked away.
// 0xd8 bytes
class SamboHead : public al::MapObjActor
{
public:
    SamboHead(const sead::SafeString& name); // 003231DC
    virtual void init(const al::ActorInitInfo& info); // 00322970 v04
    virtual void initAfterPlacement(); // 00322640 v08
    virtual void kill(); // 00322D78 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00321F88 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00321EC4 v34
    virtual void control(); // 00322DC8 v4C
    void updateBodyTrans(); // 00322038
    void blowDownWithBody(u32 msg); // 0032262C
    bool isInvincibleEnd(); // 003227D8
    void startInvincible(); // 003227EC
    void exeFall(); // 0032224C
    void appearBySwitch(); // 0032213C
    void disappearBySwitch(); // 00321FF4

    SamboBody** mBodies; // 60
    al::MtxConnector* mMtxConnector; // 64
    sead::Vector3f mInitTrans; // 68
    s32 mBodyNum; // 74
    s32 mLandBodyIndex; // 78
    sead::Matrix34f mLandMtx; // 7C
    f32 mMoveSpeed; // AC
    s32 mTurnWaitTime; // B0
    s32 mInvincibleTimer; // B4
    sead::Vector3f mPrevTrans; // B8
    sead::Vector3f mMoveEffectTrans; // C4
    EnemyStateBlowDown* mStateBlowDown; // D0
    bool* mIsBodyBlownDown; // D4
};
