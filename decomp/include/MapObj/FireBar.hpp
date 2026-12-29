#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FireBar;
struct S_001C213C;
struct S_001C213C_0;
struct S_001E7BC4_;
struct S_001E7BC4__;
struct S_001E7BC4___;
struct S_001E7BC4____;
struct S_00310580;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class ShadowMask; }

// 0x68 bytes, as far as is known
struct S_001C213C_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

// 0xc bytes, as far as is known
struct S_001E7BC4_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E7BC4__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001E7BC4___
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001E7BC4____
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00310580
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C213C
{
    S_001C213C_0* unk0; // 0
};

// One arm of flames; FireBarCore turns it.
// 0xdc bytes
class FireBar : public al::MapObjActor
{
public:
    FireBar(const sead::SafeString& name, al::ActorInitInfo* info, sead::Matrix34f* localMtx, sead::Matrix34f* baseMtx, s32* lengthType); // 00310580
    virtual void startClipped(); // 003104D4 v28
    virtual void endClipped(); // 00310418 v2C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00310484 v30
    virtual void control(); // 00310538 v4C
    void updatePose(const sead::Matrix34f& mtx); // 002700F0

    u8 unk60[0xc];
    sead::Vector3f mFrontDir; // 6C
    sead::Matrix34f mLocalMtx; // 78
    sead::Matrix34f mMtx; // A8
    s32 mLengthType; // D8
};

// 0xc4 bytes, as far as is known
class al::ShadowMask : public al::LiveActor
{
public:
    ShadowMask();
    void setInvalid(bool isInvalid); // 001D21A8

    u8 unk60[0x4];
    sead::Matrix34f* mBaseMtx; // 64
    sead::Vector3f* mTransPtr; // 68
    u8 unk6C[0x4];
    const char* mShadowName; // 70
    u8 unk74[0x8];
    sead::Vector3f mSize; // 7C
    u8 unk88[0x18];
    sead::Vector3f mSizeRate; // A0
    u8 unkAC[0x14];
    bool mIsInvalid; // C0
    u8 unkC1[0x3];
};

namespace al { void addShadowMaskCylinder(al::LiveActor* actor, const al::ActorInitInfo& info, const char* name, sead::Matrix34f* baseMtx, f32 radius, f32 height, f32 offsetX, f32 offsetY, f32 offsetZ); } // 001E6128
namespace al { al::ShadowMask* createShadowMaskCylinder(const char* name, const al::ActorInitInfo& info, sead::Vector3f* size, sead::Matrix34f* baseMtx, f32 dropLength, sead::Vector3f* transPtr, sead::Vector3f* scalePtr, sead::Vector3f* offset, sead::Vector3f* rotateDegree); } // 001E7BC4
namespace al { void initShadowKeeper(al::LiveActor* actor, s32 maxShadowNum); } // 001E7C74
namespace al { void setHitSensorMtxPtr(al::LiveActor* actor, const char* name, sead::Matrix34f* mtx); } // 001EB99C
