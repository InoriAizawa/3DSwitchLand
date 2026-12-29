#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MessageTagReplacer;
struct S_00225E14_;
struct S_00225E14_C;
struct S_00225E68;
struct S_00225E68_0;
struct S_00225F60;
struct S_00226058;
struct S_00226150;
struct S_00226244;
struct S_0022633C;
struct S_00226434;
struct S_00226434_0;
struct S_0022652C;
struct S_00226624;
struct S_0022671C;
struct S_0022671C_0;
struct S_00226814;
struct S_00226908;
struct S_00226B04;
struct S_00226B04_4;
namespace al { class LiveActor; }

// 0x1c bytes, as far as is known
struct S_00225E68_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_00226434_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_00225E14_
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_0022671C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_00226B04_4
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x28 bytes, as far as is known
struct S_00226B04
{
    s32 unk0; // 0
    S_00226B04_4* unk4; // 4
    s32 unk8; // 8
    S_00226B04_4 unkC; // C
    u8 unk10[0x6];
    u16 unk16; // 16
    sead::SafeString unk18; // 18
    sead::SafeString unk20; // 20
};

// 0x58 bytes, as far as is known
struct S_00225E68
{
    S_00225E68_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x58 bytes, as far as is known
struct S_00226434
{
    S_00226434_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x4 bytes, as far as is known
struct S_00225E14_C
{
    s32* unk0; // 0
};

// 0x55 bytes, as far as is known
struct S_00225F60
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_00226058
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_00226150
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_00226244
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_0022633C
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_0022652C
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_00226624
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_00226814
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x55 bytes, as far as is known
struct S_00226908
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x58 bytes, as far as is known
struct S_0022671C
{
    S_0022671C_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

namespace rp { void appearPopCoinsRandomVelocity(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Vector3f& dir, s32 num, f32 speed, f32 range); } // 002269FC
s32 copyStringAt(sead::WBufferedSafeString* dst, s32 at, const sead::WSafeString& src, s32 copyLength); // 00226B04
s32 replaceMessageTags(MessageTagReplacer* replacer, const char16* buffer, s32 bufferSize, const char16* message, ...); // 00226C24
