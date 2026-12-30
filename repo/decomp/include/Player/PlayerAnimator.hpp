#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001E1058_28;
struct S_001E1058_28_0;
struct S_001E1058_28_0_20;
struct S_00242AF4_28;
struct S_00242AF4_28_0;
struct S_00242B8C_10;
struct S_00242B8C_10_0;
struct S_00242B8C_14;
struct S_00242B8C_20;
struct S_00242B8C_20_0;
struct S_00242B8C_20_0_0;
struct S_00242B8C_C;
struct S_00242B8C_C_28;
struct S_00242B8C_C_28_1C;
struct S_PlayerAnimator_0;
namespace al { class AnimInterpTable; }
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_PlayerAnimator_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001E1058_28
{
    S_001E1058_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001E1058_28_0
{
    u8 unk0[0x20];
    S_001E1058_28_0_20* unk20; // 20
};

// 0x28 bytes, as far as is known
struct S_001E1058_28_0_20
{
    u8 unk0[0x24];
    al::AnimInterpTable* unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_00242AF4_28
{
    S_00242AF4_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_00242AF4_28_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x230 bytes, as far as is known
struct S_00242B8C_C
{
    u8 unk0[0x28];
    S_00242B8C_C_28* unk28; // 28
    u8 unk2C[0x1f4];
    s32 unk220; // 220
    u8 unk224[0x8];
    s32 unk22C; // 22C
};

// 0x4 bytes, as far as is known
struct S_00242B8C_20
{
    S_00242B8C_20_0* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_00242B8C_20_0_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x28 bytes, as far as is known
struct S_00242B8C_10_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00242B8C_14
{
    u8 unk0[0x14];
    s32* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00242B8C_10
{
    S_00242B8C_10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00242B8C_20_0
{
    S_00242B8C_20_0_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_00242B8C_C_28
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x8];
    S_00242B8C_C_28_1C* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_00242B8C_C_28_1C
{
    S_00242B8C_10* unk0; // 0
};

namespace al { bool isActionOneTime(al::LiveActor* actor, const char* actionName); } // 001CD6BC
namespace al { void cancelSklAnimInterp(al::LiveActor* actor); } // 001E1058
namespace al { void setSklAnimBlendWeightQuintuple(al::LiveActor* actor, f32 weight0, f32 weight1, f32 weight2, f32 weight3, f32 weight4); } // 00242AF4
namespace al { bool isMclAnimOneTime(al::LiveActor* actor, const char* animName); } // 00249464
namespace rp { void makePlayerAnimName(sead::BufferedSafeString* outName, const sead::SafeString& animName, al::LiveActor* actor, bool isUseReverse); } // 002635EC
namespace al { bool isExistSklAnim(al::LiveActor* actor); } // 002636DC
namespace al { void setSklAnimFrameAll(al::LiveActor* actor, bool isSameRate, f32 frame); } // 002636F4
namespace rp { const char* getPlayerAnimName(const sead::SafeString& animName); } // 00263820
namespace al { bool isMatAnimOneTime(al::LiveActor* actor, const char* animName); } // 00330754
namespace al { bool isSklAnimEnd(al::LiveActor* actor, s32 index); } // 003307D0
namespace al { bool isSklAnimOneTime(al::LiveActor* actor, const char* animName); } // 00330808
