#pragma once

#include "Types.hpp"

struct S_00340030_4;
namespace nw { namespace snd { class SoundArchiveGroupInfo; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }

// 0x40 bytes, as far as is known
struct S_00340030_4
{
    u8 unk0[0x3c];
    nw::snd::internal::SoundArchiveInfoBlock* unk3C; // 3C
};

// 0x4 bytes, as far as is known
class nw::snd::SoundArchiveGroupInfo
{
public:
    s32 mFileId; // 0
};
