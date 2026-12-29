#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001DB6E4_0;
namespace al { class ActorPoseKeeperBase; }

// 0x44 bytes, as far as is known
struct S_001DB6E4_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// The parent of al::ActorPoseKeeperTRSV, TFSV, TQSV and TFGSV, whose functions are called by their place in the table: 0 getRotate, 4 getScale, 8 getVelocity, C getFront, 10 getQuat, 14 getGravity, 18 getRotatePtr, 1C getScalePtr, 20 getVelocityPtr, 24 getFrontPtr, 28 getQuatPtr, 30 updatePoseRotate, 34 updatePoseQuat, 38 updatePoseMtx, 3C copyPose, 40 calcBaseMtx.
// 0x10 bytes, as far as is known
class al::ActorPoseKeeperBase
{
public:
    u8 unk0[0x4];
    sead::Vector3f mTrans; // 4
};

namespace al { void calcFrontDirByQuat(sead::Vector3f* frontDir, const sead::Quatf& quat); } // 0027A480

extern sead::Vector3f sDefaultGravity;
