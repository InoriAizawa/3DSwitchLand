#pragma once

#include "Library/Nw/EnvStatus.hpp"
#include "Types.hpp"

struct S_0022918C;
struct S_0022918C__0;
struct S_0022918C__8;
struct S_002291A8;
namespace nw { namespace snd { namespace internal { class CurveLfoParam; } } }
namespace nw { namespace snd { namespace internal { class EnvGenerator; } } }
namespace nw { namespace snd { namespace internal { class MoveValue; } } }

// A sound's volume over time, in decibels: attack, hold, decay, sustain, release.
// 0x1c bytes, as far as is known
class nw::snd::internal::EnvGenerator
{
public:
    void update(s32 msec); // 002BDE24
    f32 getValue(); // 0033E468
    nw::snd::internal::EnvGenerator* construct(); // 002BDF34
    void setHold(s32 hold); // 0022924C
    void setDecay(s32 decay); // 0022926C
    void setAttack(s32 attack); // 002292E0
    void setRelease(s32 release); // 002293B8
    void initialize(f32 decibels); // 002BDDC0
    void reset(f32 decibels); // 002BDE08

    EnvStatus mStatus; // 0
    u8 unk1[0x3];
    f32 mValue; // 4
    f32 mDecay; // 8
    f32 mRelease; // C
    f32 mAttack; // 10
    u16 mHold; // 14
    u16 mHoldCounter; // 16
    u8 mSustain; // 18
    u8 unk19[0x3];
};

// A value on its way from mOrigin to mTarget.
// 0x10 bytes, as far as is known
class nw::snd::internal::MoveValue
{
public:
    MoveValue(); // 00393508
    void setTarget(s32 frame, f32 target); // 00229078

    f32 mOrigin; // 0
    f32 mTarget; // 4
    s32 mFrame; // 8
    s32 mCounter; // C
};

// 0x4 bytes, as far as is known
struct S_0022918C
{
    S_0022918C__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002291A8
{
    S_0022918C__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022918C__0
{
    S_0022918C__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022918C__8
{
    S_0022918C__8* unk0; // 0
};

// 0x10 bytes, as far as is known
class nw::snd::internal::CurveLfoParam
{
public:
    void initialize(); // 002291E0

    f32 mDepth; // 0
    f32 mSpeed; // 4
    u32 mDelay; // 8
    u8 mRange; // C
    u8 unkD[0x3];
};

namespace nn { namespace snd { void setAuxReturnVolume(s32 bus, f32 volume); } } // 00229068
namespace nn { namespace snd { void registerAuxCallback(s32 bus, s32 callback, s32 arg); } } // 00229170
