#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ChildHitActor;
struct S_C_003CDC78_70;
struct S_C_003CDC78_74;
struct S_C_003CDC78_80;
struct S_C_003CDC78_80_10;
class SwingNeedleRoller;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }
namespace al { class SwingMovement; }

// 0x65 bytes, as far as is known
struct S_C_003CDC78_74
{
    u8 unk0[0x64];
    u8 unk64; // 64
};

// 0x14 bytes, as far as is known
struct S_C_003CDC78_80
{
    s32* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    S_C_003CDC78_80_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003CDC78_80_10
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_C_003CDC78_70
{
    u8 unk0[0x18];
    f32 unk18; // 18
};

// A roller with spikes that hangs on two chains; where the ground is higher than the lowest point of its swing, it rolls over it.
// 0xb8 bytes
class SwingNeedleRoller : public al::MapObjActor
{
public:
    SwingNeedleRoller(const sead::SafeString& a1); // 00185DF4
    virtual void init(const al::ActorInitInfo& info); // 001855B8 v04
    virtual void initAfterPlacement(); // 0018550C v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001854D0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00185378 v34
    void breakAll(); // 00185B6C
    void updatePose(); // 00256C48
    void exeSwing(); // 00185CC4
    void startByStageSwitch(); // 00185B38

    sead::Quatf mBaseQuat; // 60
    al::SwingMovement* mSwingMovement; // 70
    ChildHitActor* mRoller; // 74
    al::LiveActor* mChainRootLeft; // 78
    al::LiveActor* mChainRootRight; // 7C
    al::LiveActorGroup* mChainGroup; // 80
    sead::Vector3f mSideDir; // 84
    sead::Vector3f mFrontDir; // 90
    f32 mGroundHeight; // 9C
    f32 mLength; // A0
    f32 mRollerLength; // A4
    f32 mRollerRotateDegree; // A8
    f32 mRollerRotateSpeed; // AC
    f32 mChainOffset; // B0
    bool mIsOnGround; // B4
    bool mIsSearchGround; // B5
    u8 unkB6[0x2];
};
