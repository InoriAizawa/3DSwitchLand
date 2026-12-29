#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_0021795C_0;
struct S_002179B8;
struct S_002179B8_0;
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_002179B8
{
    S_002179B8_0* unk0; // 0
};

// 0x70 bytes, as far as is known
struct S_002179B8_0
{
    u8 unk0[0x6c];
    s32 unk6C; // 6C
};

// 0x10 bytes, as far as is known
struct S_0021795C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

namespace al { const char* toCString(const sead::SafeString& string); } // 002178DC
namespace rp { void rotateCoin(al::LiveActor* actor, const sead::Quatf& poseQuat, f32 offsetDegree); } // 002178FC
namespace al { void stopScene(s32 frame); } // 0021798C
namespace rp { void hidePuppetModel(PlayerBindPuppet* puppet); } // 002179B8
namespace rp { s32 getGoalHeightRate(); } // 002179C4
