#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindEndParam;
class PlayerBindPuppet;
struct S_00272DF4;
struct S_0027303C;
struct S_0027303C_0;
struct S_00273048;
struct S_00273048_0;
struct S_00273098;
struct S_00273098_0;
struct S_002730A4;
struct S_002730A4_0;
namespace al { class ActorInitInfo; }

// 0x30 bytes, as far as is known
struct S_00272DF4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    al::KeyPose unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0027303C
{
    S_0027303C_0* unk0; // 0
};

// 0x4c bytes, as far as is known
struct S_0027303C_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0x4 bytes, as far as is known
struct S_00273048
{
    S_00273048_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00273048_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00273098
{
    S_00273098_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00273098_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_002730A4
{
    S_002730A4_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_002730A4_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

namespace al { void getLinksTransAndQuat(sead::Vector3f* outTrans, sead::Quatf* outQuat, const al::ActorInitInfo& info, s32 index); } // 00272DF4
namespace rp { void stopTimeLimit(); } // 00272EF4
namespace al { void makeMtxRotateUpFront(sead::Matrix34f* mtx, const sead::Vector3f& up, const sead::Vector3f& front); } // 00272F58
namespace rp { void endPuppetAndNull(PlayerBindPuppet** puppet, PlayerBindEndParam* param); } // 00273000
namespace rp { void startPuppetAction(PlayerBindPuppet* puppet, const sead::SafeString& actionName); } // 0027303C
namespace rp { void setPuppetVelocity(PlayerBindPuppet* puppet, const sead::Vector3f& velocity); } // 00273048
namespace al { f32 verticalizeVec(sead::Vector3f* out, const sead::Vector3f& dir, const sead::Vector3f& vec); } // 00273064
namespace rp { sead::Vector3f& getPuppetVelocity(PlayerBindPuppet* puppet); } // 0027308C
namespace rp { void setPuppetFront(PlayerBindPuppet* puppet, const sead::Vector3f& front); } // 00273098
namespace rp { sead::Vector3f& getPuppetInputDir(PlayerBindPuppet* puppet); } // 002730A4
namespace rp { bool isPadTriggerJump(s32 port); } // 002730C4
namespace al { bool tryGetArg7(s32* arg, const al::ActorInitInfo& info); } // 002730F0
