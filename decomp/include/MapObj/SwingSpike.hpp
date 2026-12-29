#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003C5330_70;
struct S_C_003C5330_74;
struct S_C_003C5330_74_10;
struct S_C_003C5330_7C;
struct S_C_003C5330_7C_0;
class SwingSpike;
class SwingSpikeHead;
class SwingSpikeNrvSwing;
class SwitchRotateMapPartsNrvMove;
class SwitchSlideMapPartsNrvStop;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }
namespace al { class SwingMovement; }

// 0x14 bytes, as far as is known
struct S_C_003C5330_74
{
    s32* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    S_C_003C5330_74_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003C5330_74_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C5330_7C
{
    S_C_003C5330_7C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C5330_7C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x1c bytes, as far as is known
struct S_C_003C5330_70
{
    u8 unk0[0x18];
    f32 unk18; // 18
};

// A spiked iron ball that swings on a chain; a player who is invincible smashes it.
// 0x8c bytes
class SwingSpike : public al::MapObjActor
{
public:
    SwingSpike(const sead::SafeString& a1); // 00124D8C
    virtual void init(const al::ActorInitInfo& info); // 001248F4 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001248C0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001246E4 v34
    void updatePose(); // 00274000
    void startByStageSwitch(); // 00124C4C

    sead::Quatf mBaseQuat; // 60
    al::SwingMovement* mSwingMovement; // 70
    al::LiveActorGroup* mChainGroup; // 74
    SwingSpikeHead* mHead; // 78
    al::BreakModel* mHeadBreakModel; // 7C
    al::LiveActor* mChainRootModel; // 80
    f32 mLength; // 84
    f32 mPrevAngle; // 88
};

extern SwingSpikeNrvSwing sSwingSpikeNrvSwing;
extern SwitchRotateMapPartsNrvMove sSwitchRotateMapPartsNrvMove;
extern SwitchSlideMapPartsNrvStop sSwitchSlideMapPartsNrvStop;
