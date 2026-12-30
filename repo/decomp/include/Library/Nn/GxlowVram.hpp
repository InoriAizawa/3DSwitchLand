#pragma once

#include "Types.hpp"

namespace nn { namespace gxlow { u32 getVramEndAddress(s32 area); } } // 0028E238
namespace nn { namespace gxlow { u32 getVramStartAddress(s32 area); } } // 0028E278
namespace sead { void* allocFromCurrentHeap(u32 size, s32 alignment); } // 0028E2CC
