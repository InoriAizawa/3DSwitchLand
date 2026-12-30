#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0023F234_4;
struct S_0023F234_4_0;
struct S_0023F234_8;
namespace al { class ByamlIter; }
namespace al { class EffectActionInfo; }
namespace al { class EffectEmitter; }
namespace al { class EffectInfo; }
namespace al { class EffectResourceInfo; }
namespace al { class EffectSystem; }
namespace nw { namespace eft { class Handle; } }

// 0xc bytes, as far as is known
class al::EffectEmitter
{
public:
    EffectEmitter(al::EffectSystem* effectSystem, al::EffectResourceInfo* resourceInfo); // 001C5AAC
    void releaseIfDead(); // 001C5A80
    bool tryDelete(bool isKillParticle); // 0023EF88
    bool isAlive(); // 0023F454
    void setStopCalc(bool isStopCalc); // 001C5A68
    bool isNeedEmit(); // 0023F234
    void emit(sead::Matrix34f* mtx, sead::Vector3f* trans, s32 drawGroup); // 0023F48C

    al::EffectSystem* mEffectSystem; // 0
    nw::eft::Handle* mHandle; // 4
    al::EffectResourceInfo* mResourceInfo; // 8
};

// An effect of an actor, from EffectDataTable: what it is made of, where it goes and which actions play it.
// 0x50 bytes, as far as is known
class al::EffectInfo
{
public:
    EffectInfo(); // 001BB858

    const char* mName; // 0
    s32 mResourceNum; // 4
    al::EffectResourceInfo* mResourceInfos; // 8
    s32 mDrawGroup; // C
    const char* mJointName; // 10
    sead::Vector3f mPosOffset; // 14
    f32 mScale; // 20
    f32 mParticleScale; // 24
    f32 mEmitRatio; // 28
    sead::Color4f mColor; // 2C
    bool mIsEmitIgnoreRotate; // 3C
    bool mIsEmitIgnoreScale; // 3D
    bool mIsDeleteAtClipping; // 3E
    bool mIsFollowPos; // 3F
    bool mIsFollowMtx; // 40
    bool mIsNeedProgramInfo; // 41
    bool mIsSetFollowPosPtr; // 42
    u8 unk43[0x1];
    bool mIsDirectPos; // 44
    bool mIsExistPosOffset; // 45
    bool mIsExistColor; // 46
    u8 unk47[0x1];
    s32 mActionNum; // 48
    al::EffectActionInfo* mActionInfos; // 4C
};

// 0xe bytes, as far as is known
struct S_0023F234_8
{
    u8 unk0[0xc];
    u8 unkC; // C
    u8 unkD; // D
};

// 0x8 bytes, as far as is known
struct S_0023F234_4
{
    S_0023F234_4_0* unk0; // 0
    s32 unk4; // 4
};

// 0x1d0 bytes, as far as is known
struct S_0023F234_4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x1bc];
    u8 unk1CC; // 1CC
    u8 unk1CD[0x3];
};

namespace al { void setEmitterMtx(al::EffectEmitter* emitter, al::EffectInfo* info, sead::Matrix34f* mtx); } // 0023F28C
namespace al { bool tryGetRailPointTrans(sead::Vector3f* trans, const al::ByamlIter& pointIter); } // 0023F548
