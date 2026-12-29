#pragma once

#include "Types.hpp"

namespace nw { namespace ut { class BinaryBlockHeader; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x8 bytes, as far as is known
class nw::ut::BinaryBlockHeader
{
public:
    u32 mKind; // 0
    u32 mSize; // 4
};

namespace nw { namespace ut { nw::ut::BinaryBlockHeader* getNextBinaryBlock(nw::ut::BinaryFileHeader* file, nw::ut::BinaryBlockHeader* block); } } // 00298158
