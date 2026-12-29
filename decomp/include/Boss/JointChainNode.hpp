#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class PunpunBoomerang;
class PunpunNrvBattle;
struct S_00128FF4;
struct S_001E69CC_C;
struct S_001E8648;
struct S_0024B9A0;
struct S_0024B9A0_0;
namespace al { class JointChain; }
namespace al { class JointChainNode; }
namespace al { class LiveActor; }
namespace nw { namespace gfx { class Model; } }

// 0x2c bytes, as far as is known
class al::JointChainNode
{
public:
    JointChainNode(); // 001E6C18

    s32 mJointIndex; // 0
    sead::Vector3f mTrans; // 4
    sead::Vector3f mVelocity; // 10
    sead::Vector3f mTargetTrans; // 1C
    sead::Matrix34f* mMtx; // 28
};

// 0x4 bytes, as far as is known
struct S_001E8648
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0024B9A0
{
    S_0024B9A0_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0024B9A0_0
{
    u8 unk0[0x8];
    nw::gfx::Model* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001E69CC_C
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_00128FF4
{
    u8 unk0[0x8];
    nw::gfx::Model* unk8; // 8
    u8 unkC[0xc];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

namespace rp { sead::PtrArrayImpl* constructBoomerangArray(sead::PtrArrayImpl* array); } // 00157C98
namespace al { al::JointChain* createJointChain(al::LiveActor* actor, s32 jointNum, const char* tipJointName); } // 001E8648
namespace rp { void addBoomerang(sead::PtrArrayImpl* array, PunpunBoomerang* boomerang); } // 002628B8
const char* func_0032AEC8(); // 0032AEC8

extern PunpunNrvBattle sPunpunNrvBattle;
