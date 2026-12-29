#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

struct S_C_003D907C_C;
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class ChannelDisposer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }

// 0x138 bytes, as far as is known
struct S_C_003D907C_C
{
    u8 unk0[0xc5];
    u8 unkC5; // C5
    u8 unkC6; // C6
    u8 unkC7; // C7
    u8 unkC8[0x64];
    s32 unk12C; // 12C
    s32 unk130; // 130
    nw::snd::internal::driver::MultiVoice* unk134; // 134
};

// 0x10 bytes, as far as is known
class nw::snd::internal::driver::ChannelDisposer
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void invalidateData(s32 start, s32 end); // 002C8604 v08

    nw::ut::internal::LinkListNode mDisposeLink; // 4
    nw::snd::internal::driver::Channel* mChannel; // C
};

namespace nw { namespace snd { namespace internal { namespace Util { s32 getByteBySample(s32 sampleCount, s32 format); } } } } // 002C1A14
