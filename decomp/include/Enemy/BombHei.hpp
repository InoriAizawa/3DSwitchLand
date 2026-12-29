#pragma once

#include "Enemy/IThrowable.hpp"
#include "Library/Collision/CollisionLocation.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BombHei;
class BombHeiNrvBlowDown;
class BombHeiNrvChase;
class BombHeiNrvExplosion;
class BombHeiNrvFall;
class BombHeiNrvFireBallHit;
class BombHeiNrvKicked;
class BombHeiNrvThrow;
class BombHeiNrvTrampleEnd;
class BombHeiNrvTrampleLoop;
class BombHeiNrvTrampleStart;
class BombHeiNrvWaitExplosion;
class BombHeiNrvWander;
class EnemyStateBlowDown;
class WalkerStateChase;
class WalkerStateChaseParam;
class WalkerStateParam;
class WalkerStateWander;
class WalkerStateWanderParam;
namespace al { class ActorInitInfo; }
namespace al { class ArrowHitInfoPool; }
namespace al { class CollisionParts; }
namespace al { class HitSensor; }
namespace al { class KCPrismData; }
namespace al { class KCollisionServer; }
namespace al { class LiveActor; }
namespace al { class SphereHitInfoPool; }
namespace al { class TriangleFilterBase; }

// One piece of collision (a kcl file) and where it stands now and stood a frame ago; its scale has to be the same on all axes (mEqualScaleType: 1 takes the average, 2 takes one).
// 0x148 bytes, as far as is known
class al::CollisionParts
{
public:
    CollisionParts(void* kcl, void* attributes); // 001C9C84
    void resetAllMtx(const sead::Matrix34f& mtx); // 001C96F4
    void resetAllMtx(); // 001C9794
    void validate(); // 001C9834
    void resetAllMtxPrivate(const sead::Matrix34f& mtx); // 0024C47C
    void syncMtx(const sead::Matrix34f& mtx); // 0024C510
    f32 makeEqualScale(sead::Matrix34f* mtx); // 0024C530
    void initParts(const sead::Matrix34f& mtx); // 001C9870
    void updateMtx(); // 001C9968
    void invalidate(); // 001C96B8
    void update(); // 001DEBD8
    s32 checkStrikeArrow(al::ArrowHitInfoPool* pool, const sead::Vector3f& start, const sead::Vector3f& arrow, al::TriangleFilterBase* triangleFilter); // 00331A9C
    s32 checkStrikeSphere(al::SphereHitInfoPool* pool, const sead::Vector3f& position, s32 isMovingReaction, f32 radius, al::TriangleFilterBase* triangleFilter); // 00331D04
    s32 checkStrikeSphereCore(al::SphereHitInfoPool* pool, const sead::Vector3f& position, const sead::Vector3f& localPosition, f32 localRadius, const sead::Vector3f& movingReaction, al::TriangleFilterBase* triangleFilter); // 00331FA0
    s32 checkStrikeSphereForPlayer(al::SphereHitInfoPool* pool, const sead::Vector3f& position, al::TriangleFilterBase* triangleFilter, f32 radius); // 003321CC
    s32 checkStrikeSphereForPlayerCore(al::SphereHitInfoPool* pool, const sead::Vector3f& position, const sead::Vector3f& localPosition, f32 localRadius, const sead::Vector3f& movingReaction, al::TriangleFilterBase* triangleFilter); // 003323BC
    void calcCollidePosition(sead::Vector3f* position, const sead::Vector3f& localPosition, al::KCPrismData* prism, CollisionLocation location); // 00249CDC
    void calcMoveQuat(sead::Quatf* outQuat); // 00331F60
    void syncMtx(); // 001C9810

    sead::ListNode mListNode; // 0
    al::CollisionParts* mListData; // 8
    sead::ListImpl* mList; // C
    sead::Matrix34f* mSyncMtx; // 10
    sead::Matrix34f mNextBaseMtx; // 14
    sead::Matrix34f mBaseMtx; // 44
    sead::Matrix34f mBaseInvMtx; // 74
    sead::Matrix34f mPrevBaseMtx; // A4
    sead::Matrix34f mPrevBaseInvMtx; // D4
    sead::Vector3f mInvMtxScale; // 104
    f32 mInvScale; // 110
    f32 mInvScaleReciprocal; // 114
    s32 mPriority; // 118
    al::KCollisionServer* mCollisionServer; // 11C
    al::HitSensor* mConnectedSensor; // 120
    const char* mSpecialPurpose; // 124
    sead::Vector3f mBaseMtxScale; // 128
    s32 mFramesSinceMoved; // 134
    f32 mBoundingRadius; // 138
    f32 mBaseScale; // 13C
    bool mIsValid; // 140
    bool mIsJustValidated; // 141
    u8 unk142[0x2];
    u8 mEqualScaleType; // 144
    u8 unk145[0x3];
};

// A Bob-omb: it lights its fuse when it finds the player or is hit, and blows up when the time is over.
// 0x8c bytes
class BombHei : public al::MapObjActor, public IThrowable
{
public:
    BombHei(const sead::SafeString& name); // 0025C138
    virtual void init(const al::ActorInitInfo& info); // 0030E5B8 v04
    virtual void makeActorAppeared(); // 0030E55C v10
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030E2FC v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030DD30 v34
    virtual void control(); // 0030E670 v4C
    virtual bool isEnableThrow() { return true; } // 003779B4 for its second parent, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v64
    void initNerveStates(); // 0030EC68
    void updateVelocity(); // 00217F60
    bool updateBound(); // 0030E460
    void exeWander(); // 0030EB54

    WalkerStateChase* mStateChase; // 64
    WalkerStateWander* mStateWander; // 68
    EnemyStateBlowDown* mStateBlowDown; // 6C
    s32 mWallHitTimer; // 70
    s32 mExplosionTimer; // 74
    s32 mExplosionTime; // 78
    f32 unk7C; // 7C
    f32 mFindDistance; // 80
    bool mIsFuseLit; // 84
    u8 unk85[0x3];
    f32 mRotateSpeed; // 88
};

namespace al { void calcFloorMoveQuat(al::LiveActor* actor, sead::Quatf* outQuat); } // 0033746C

extern BombHeiNrvFall sBombHeiNrvFall;
extern BombHeiNrvWander sBombHeiNrvWander;
extern BombHeiNrvChase sBombHeiNrvChase;
extern BombHeiNrvThrow sBombHeiNrvThrow;
extern BombHeiNrvTrampleStart sBombHeiNrvTrampleStart;
extern BombHeiNrvTrampleLoop sBombHeiNrvTrampleLoop;
extern BombHeiNrvTrampleEnd sBombHeiNrvTrampleEnd;
extern BombHeiNrvKicked sBombHeiNrvKicked;
extern BombHeiNrvWaitExplosion sBombHeiNrvWaitExplosion;
extern BombHeiNrvFireBallHit sBombHeiNrvFireBallHit;
extern BombHeiNrvExplosion sBombHeiNrvExplosion;
extern BombHeiNrvBlowDown sBombHeiNrvBlowDown;
extern WalkerStateParam sBombHeiWalkerStateParam;
extern WalkerStateChaseParam sBombHeiWalkerStateChaseParam;
extern WalkerStateWanderParam sBombHeiWalkerStateWanderParam;
