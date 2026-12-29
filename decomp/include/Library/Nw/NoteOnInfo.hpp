#pragma once

#include "Types.hpp"

struct S_002C2818_C4;
struct S_002C2A1C_C4;
struct S_002C6780_0;
struct S_002C687C_78;
struct S_002C687C_78_0;
struct S_002C68A4;
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class NoteOnInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// 0x14 bytes, as far as is known
struct S_002C6780_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_002C687C_78_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002C68A4
{
    s32 unk0; // 0
};

// 0x13c bytes, as far as is known
struct S_002C2818_C4
{
    u8 unk0[0x138];
    S_002C2818_C4* unk138; // 138
};

// 0x13c bytes, as far as is known
struct S_002C2A1C_C4
{
    u8 unk0[0xc5];
    u8 unkC5; // C5
    u8 unkC6; // C6
    u8 unkC7[0x6d];
    nw::snd::internal::driver::MultiVoice* unk134; // 134
    S_002C2A1C_C4* unk138; // 138
};

// 0x4 bytes, as far as is known
struct S_002C687C_78
{
    S_002C687C_78_0* unk0; // 0
};

// 0x20 bytes, as far as is known
class nw::snd::internal::driver::NoteOnInfo
{
public:
    s32 mProgramNo; // 0
    s32 mKey; // 4
    s32 mVelocity; // 8
    s32 mLength; // C
    s32 mInitPan; // 10
    s32 mPriority; // 14
    s32 mChannelCallback; // 18
    nw::snd::internal::driver::SequenceTrack* mChannelCallbackArg; // 1C
};
