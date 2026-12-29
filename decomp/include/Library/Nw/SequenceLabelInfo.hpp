#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SequenceLabelInfo; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::SequenceLabelInfo
{
public:
    u8 unk0[0x4];
    u32 mSequenceOffset; // 4
    u32 mNameLength; // 8
    char mName[4]; // C
};
