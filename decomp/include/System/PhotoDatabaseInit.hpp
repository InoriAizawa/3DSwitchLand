#pragma once

#include "Library/Nn/HeapBase.hpp"
#include "Types.hpp"

struct S_002FA088;
namespace nn { namespace fnd { class IAllocator; } }

// 0x18 bytes, as far as is known
struct S_002FA088
{
    s32 unk0; // 0
    nn::fnd::HeapBase unk4; // 4
};

namespace rp { void finalizePhotoDatabase(); } // 002FA048
namespace rp { void initPhotoDatabaseSdmc(nn::fnd::IAllocator* allocator); } // 002FA088

extern bool sIsPhotoDatabaseInitialized;
