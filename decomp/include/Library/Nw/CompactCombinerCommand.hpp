#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class CompactCombinerCommand; } }

// 0x28 bytes, as far as is known
class nw::eft::CompactCombinerCommand
{
public:
    u32 mCommand[10]; // 0
};
