#pragma once

#include "Types.hpp"

struct S_001C9E7C_0;
struct S_001C9EEC_0;
namespace al { class SoundVolumeControl; }
namespace al { class SoundVolumeControlLink; }

// 0x18 bytes, as far as is known
struct S_001C9E7C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_001C9EEC_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

// 0x8 bytes, as far as is known
class al::SoundVolumeControlLink
{
public:
    SoundVolumeControlLink(); // 001C9F28

    al::SoundVolumeControl* mControl; // 0
    s32 mChangeCount; // 4
};
