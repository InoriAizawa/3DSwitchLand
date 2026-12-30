#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PunpunParam;
struct S_00128FF4;
struct S_C_003D2E38_68_0;
struct S_C_003D2E38_68_1C;
namespace al { class JointChain; }
namespace al { class JointChainNode; }
namespace al { class ModelKeeper; }

// 0x40 bytes, as far as is known
struct S_C_003D2E38_68_0
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
    sead::Matrix34f unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003D2E38_68_1C
{
    S_00128FF4* unk0; // 0
};

// Joints that lag behind like hair on springs; the first of them stands for the tip and has no joint.
// 0x24 bytes, as far as is known
class al::JointChain
{
public:
    JointChain(al::ModelKeeper* modelKeeper, s32 nodeNumMax); // 001E6C58
    void addJoint(s32 jointIndex); // 001E69CC
    bool calcJointMtx(sead::Matrix34f* mtx, s32 jointIndex); // 001E6A68

    al::JointChainNode* mNodes; // 0
    s32 mCapacity; // 4
    s32 mHead; // 8
    s32 mNodeNum; // C
    f32 mPullRate; // 10
    f32 mBrakeRate; // 14
    f32 mVelocityScale; // 18
    al::ModelKeeper* mModelKeeper; // 1C
    bool mIsCalculating; // 20
    u8 unk21[0x3];
};

// 0x4 bytes, as far as is known
class PunpunParam
{
public:
    f32 mBoomerangDistance; // 0
};
