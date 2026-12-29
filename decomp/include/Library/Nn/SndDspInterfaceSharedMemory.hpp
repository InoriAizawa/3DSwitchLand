#pragma once

#include "Types.hpp"

struct S_001F8BD0_8;
namespace nn { namespace os { class CriticalSection; } }

// A lock that the same thread may take several times; mCounter is 1 while it is free.
// 0xc bytes, as far as is known
class nn::os::CriticalSection
{
public:
    ~CriticalSection(); // 001EFAC8
    void enterImpl(); // 0023D534
    void enterImplWithoutBarrier(); // 0028EC00

    s32 mLock; // 0
    s32 mOwner; // 4
    s32 mLockCount; // 8
};

// 0x4 bytes, as far as is known
struct S_001F8BD0_8
{
    u8 unk0[0x4];
};
