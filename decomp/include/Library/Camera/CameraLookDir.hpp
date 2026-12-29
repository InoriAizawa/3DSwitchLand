#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00263584;
struct S_00263584_28;
struct S_00263584_28_0;
namespace al { class AnimPlayerSimple; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_00263584_28
{
    S_00263584_28_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_00263584_28_0
{
    u8 unk0[0x2c];
    al::AnimPlayerSimple* unk2C; // 2C
};

// 0x2c bytes, as far as is known
struct S_00263584
{
    u8 unk0[0x28];
    S_00263584_28* unk28; // 28
};

namespace al { bool isMtpAnimPlaying(al::LiveActor* actor, const char* animName); } // 00263584
namespace al { void calcCameraLookDir(sead::Vector3f* lookDir); } // 002635AC
