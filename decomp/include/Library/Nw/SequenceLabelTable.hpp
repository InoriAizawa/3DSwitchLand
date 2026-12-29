#pragma once

#include "Library/Nw/SequenceLabelReference.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SequenceLabelTable; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::SequenceLabelTable
{
public:
    s32 mLabelCount; // 0
    nw::snd::internal::SequenceLabelReference mLabels[1]; // 4
};
