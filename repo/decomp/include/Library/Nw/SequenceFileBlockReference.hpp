#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SequenceFileBlockReference; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::SequenceFileBlockReference
{
public:
    u16 mTypeId; // 0
    u8 unk2[0x2];
    u32 mOffset; // 4
    u32 mSize; // 8
};
