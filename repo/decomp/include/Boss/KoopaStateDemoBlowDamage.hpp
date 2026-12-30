#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Koopa;
class KoopaMovePoint;
class KoopaMovePointKeeper;
class KoopaStateDemoBlowDamage;
class KoopaStateDemoBlowDamageNrvBlow;
class KoopaStateDemoBlowDamageNrvBreakPillar;
class KoopaStateDemoBlowDamageNrvEnd;
class KoopaStateDemoBlowDamageNrvFlinch;
class KoopaStateDemoBlowDamageNrvRun;
class KoopaStateDemoBlowDamageNrvSwitchOn;
struct S_00142ADC_64;
struct S_0015ECD8_8;
struct S_0015ECD8_8_8;
struct S_0015ECD8_8_8_0;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class ParabolicPath; }

// 0xc bytes, as far as is known
struct S_00142ADC_64
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0015ECD8_8_8
{
    S_0015ECD8_8_8_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0015ECD8_8
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0015ECD8_8_8* unk8; // 8
};

// 0x74 bytes, as far as is known
struct S_0015ECD8_8_8_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
    u8 unk64[0xc];
    u8 unk70; // 70
    u8 unk71[0x3];
};

// The player has pressed the switch: Bowser is startled, the floor breaks and he is blown away.
// 0x1c bytes
class KoopaStateDemoBlowDamage : public al::NerveStateBase
{
public:
    KoopaStateDemoBlowDamage(Koopa* koopa); // 00189698
    virtual void appear(); // 001894F8 v10
    virtual void kill(); // 001894C8 v14
    virtual void control(); // 00189694 v1C

    Koopa* mKoopa; // C
    sead::Vector3f mCameraTarget; // 10
};

// The places Bowser jumps to, and the jump from one to the next.
// 0x48 bytes, as far as is known
class KoopaMovePointKeeper
{
public:
    KoopaMovePointKeeper(al::LiveActor* host, const al::ActorInitInfo& info); // 0015ED1C
    KoopaMovePoint* getCurrentPoint(); // 00267BF4
    void setPoint(s32 index); // 00267594
    s32 findPointInRange(const sead::Vector3f& trans); // 00267690
    bool selectNearestPoint(const sead::Vector3f& trans, s32 areaId, s32 kind, bool isIncludeCurrent); // 00267820
    bool selectNextPoint(s32 areaId, s32 kind); // 0015EB04
    void invalidateAreaPoints(s32 areaId); // 0015ECD8

    al::LiveActor* mHost; // 0
    al::ParabolicPath* mPath; // 4
    sead::PtrArrayImpl* mPoints; // 8
    s32 mPointIndex; // C
    sead::Vector3f mStartTrans; // 10
    sead::Quatf mStartQuat; // 1C
    sead::Vector3f mEndTrans; // 2C
    sead::Quatf mEndQuat; // 38
};

extern KoopaStateDemoBlowDamageNrvRun sKoopaStateDemoBlowDamageNrvRun;
extern KoopaStateDemoBlowDamageNrvFlinch sKoopaStateDemoBlowDamageNrvFlinch;
extern KoopaStateDemoBlowDamageNrvBreakPillar sKoopaStateDemoBlowDamageNrvBreakPillar;
extern KoopaStateDemoBlowDamageNrvSwitchOn sKoopaStateDemoBlowDamageNrvSwitchOn;
extern KoopaStateDemoBlowDamageNrvBlow sKoopaStateDemoBlowDamageNrvBlow;
extern KoopaStateDemoBlowDamageNrvEnd sKoopaStateDemoBlowDamageNrvEnd;
