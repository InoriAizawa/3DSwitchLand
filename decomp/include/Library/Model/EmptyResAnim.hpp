#pragma once

#include "Types.hpp"

struct S_0024E494__0;
namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace os { class IAllocator; } }

// 0xc bytes, as far as is known
struct S_0024E494__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

namespace al { nw::anim::ResAnim* createEmptyResAnim(nw::os::IAllocator* allocator, const char* targetAnimGroupName); } // 0024E494
