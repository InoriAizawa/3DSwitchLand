#pragma once

#include "Enemy/KillerKind.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// Shoots a Killer every mInterval frames; every few shots it may be one of a second kind.
// 0xac bytes
class KillerGenerator : public al::MapObjActor
{
public:
    KillerGenerator(const sead::SafeString& name); // 0015E9B8
    virtual void init(const al::ActorInitInfo& info); // 0027F530 v04
    bool tryAppearSuperLeaf(al::LiveActor* killer); // 00279D90
    bool tryAppearCountUpCoin(al::LiveActor* killer); // 00279D4C
    bool tryAppearCoin(al::LiveActor* killer, EnemyStateBlowDown* blowDownState); // 0015E800
    bool tryAppearCountUpCoinThree(al::LiveActor* killer); // 0015E84C

    al::LiveActorGroup* mKillerGroup; // 60
    al::LiveActorGroup* mSubKillerGroup; // 64
    s32 mFirstInterval; // 68
    s32 mInterval; // 6C
    s32 mKillerLifeStep; // 70
    f32 mKillerSpeed; // 74
    s32 mFirstPrepareStep; // 78
    s32 mPrepareStep; // 7C
    s32 mSubKillerInterval; // 80
    s32 mGenerateCount; // 84
    s32 mSuperLeafCount; // 88
    KillerKind mKillerKind; // 8C
    KillerKind mSubKillerKind; // 90
    bool mIsKillerCollide; // 94
    u8 unk95[0x3];
    s32 mSuperLeafInterval; // 98
    s32 mAppearedSuperLeafNum; // 9C
    s32 mMaxSuperLeafNum; // A0
    s32 mAppearedCoinNum; // A4
    s32 mMaxCoinNum; // A8
};
