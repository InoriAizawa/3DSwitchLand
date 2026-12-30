#pragma once

#include "Types.hpp"

struct S_00242DE8;
struct S_00242DE8_;
struct S_00242DE8__0;
namespace nw { namespace snd { class SequenceSoundHandle; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { namespace internal { class SequenceSound; } } }

// 0x4 bytes, as far as is known
class nw::snd::SequenceSoundHandle
{
public:
    SequenceSoundHandle(nw::snd::SoundHandle* handle); // 00242D54
    void detachSound(); // 00242D20

    nw::snd::internal::SequenceSound* mSound; // 0
};

// 0x4 bytes, as far as is known
struct S_00242DE8_
{
    S_00242DE8__0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00242DE8__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00242DE8
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
