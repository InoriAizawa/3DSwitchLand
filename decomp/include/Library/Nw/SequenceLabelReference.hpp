#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SequenceLabelReference; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::SequenceLabelReference
{
public:
    u16 mTypeId; // 0
    u8 unk2[0x2];
    u32 mOffset; // 4
};
