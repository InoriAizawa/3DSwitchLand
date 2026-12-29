#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_00334154;
namespace al { class ActorInitInfo; }
namespace al { class ShadowMaskBase; }

// 0xc bytes, as far as is known
struct S_00334154
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// A shadow of an actor: a shape that follows a joint or a position and falls along gravity or away from a light. al::ShadowMask is the same class as the tools saw it from outside.
// 0xc4 bytes
class al::ShadowMaskBase : public al::LiveActor
{
public:
    ShadowMaskBase(const char* name); // 001D21F4
    virtual void appear(); // 001D21E0 v0C
    virtual void initShadowMask(const al::ActorInitInfo& info, const char* executorName); // 001D20F4 v60
    virtual void initExecutorAndScale(const al::ActorInitInfo& info, const char* executorName); // 001D20F8 v64
    virtual void updateShadowMask(); // 001D2178 v68
    virtual void calcShadowDirection(sead::Vector3f* direction, const sead::Vector3f& position); // 00334154 v6C
    void calcShadowScale(sead::Vector3f* scale); // 0033410C
    void updateRotateQuat(); // 001D217C

    s32 mShapeType; // 60
    sead::Matrix34f* mBaseMtx; // 64
    sead::Vector3f* mTransPtr; // 68
    sead::Vector3f* mScalePtr; // 6C
    const char* mShadowName; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    sead::Vector3f mSize; // 7C
    sead::Vector3f mOffset; // 88
    sead::Vector3f mRotateDegree; // 94
    sead::Vector3f mSizeRate; // A0
    sead::Quatf mRotateQuat; // AC
    f32 mDropLength; // BC
    bool mIsInvalid; // C0
    u8 unkC1[0x3];
};
