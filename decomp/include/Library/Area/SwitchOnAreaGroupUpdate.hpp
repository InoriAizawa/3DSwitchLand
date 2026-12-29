#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0026D29C;
struct S_0026D2F4;
struct S_0026D2F4_0;
struct S_0026D348;
struct S_0026D348_0;
namespace al { class IUseAudioKeeper; }
namespace al { class Se; }

// 0x5c bytes, as far as is known
struct S_0026D29C
{
    u8 unk0[0x58];
    f32 unk58; // 58
};

// 0x4 bytes, as far as is known
struct S_0026D2F4
{
    S_0026D2F4_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0026D2F4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0026D348
{
    S_0026D348_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0026D348_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

namespace al { bool isInDeathArea(const sead::Vector3f& position); } // 0026D264
namespace al { void holdSeByNameWithVolumePitch(al::IUseAudioKeeper* user, const sead::SafeString& name, f32 volume, f32 pitch); } // 0026D29C
namespace al { void setSePitch(al::Se* sound, f32 pitch); } // 0026D2F4
