#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001DF7F8_;
struct S_001DF7F8_1C;
struct S_001DF7F8__;
struct S_001DF8F4;
struct S_001DF8F4_;
namespace al { class JointLookAtController; }
namespace al { class JointLookAtInfo; }

// 0xc bytes, as far as is known
struct S_001DF8F4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001DF8F4_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001DF7F8_1C
{
    u8 unk0[0x4];
};

// 0x24 bytes, as far as is known
class al::JointLookAtController
{
public:
    JointLookAtController(s32 num, sead::Matrix34f* baseMtx); // 001E04D4
    bool calcJoint(sead::Matrix34f* mtx, s32 jointIndex); // 001DFB3C
    void setTargetPos(const sead::Vector3f& targetPos); // 0026CBF0
    void appendJoint(s32 jointIndex, sead::Vector2f* rangeYaw, sead::Vector2f* rangePitch, f32 rate, sead::Vector3f* jointFront, sead::Vector3f* jointUp, sead::Matrix34f* baseJointMtx, sead::Vector3f* baseFront, sead::Vector3f* baseUp); // 001DF8F4
    void appendJoint(s32 jointIndex, sead::Vector2f* rangeYaw, sead::Vector2f* rangePitch, f32 rate, sead::Vector3f* jointFront, sead::Vector3f* jointUp); // 001DF7F8

    sead::Vector3f mTargetPos; // 0
    sead::Matrix34f* mBaseMtx; // C
    al::JointLookAtInfo* mInfos; // 10
    s32 mMaxInfoNum; // 14
    s32 mFirstIndex; // 18
    s32 mInfoNum; // 1C
    bool mIsValid; // 20
    bool mIsKeepQuatOutOfView; // 21
    u8 unk22[0x2];
};

// 0xc bytes, as far as is known
struct S_001DF7F8_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001DF7F8__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x88 bytes, as far as is known
class al::JointLookAtInfo
{
public:
    JointLookAtInfo(); // 001DF858

    s32 mJointIndex; // 0
    f32 mYawMin; // 4
    f32 mYawMax; // 8
    f32 mPitchMin; // C
    f32 mPitchMax; // 10
    sead::Vector3f mJointUp; // 14
    sead::Vector3f mJointSide; // 20
    sead::Vector3f mJointFront; // 2C
    sead::Quatf mQuat; // 38
    sead::Quatf mTargetQuat; // 48
    bool mIsLooking; // 58
    u8 unk59[0x3];
    f32 mInterpoleRate; // 5C
    sead::Matrix34f* mBaseJointMtx; // 60
    sead::Vector3f mBaseFront; // 64
    sead::Vector3f mBaseUp; // 70
    sead::Vector3f mBaseSide; // 7C
};
