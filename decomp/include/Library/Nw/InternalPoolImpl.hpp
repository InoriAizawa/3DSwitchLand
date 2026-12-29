#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class PoolImpl; } } }

// Free pieces of memory of one size: the first one, in which the address of the next one lies.
// 0x4 bytes, as far as is known
class nw::snd::internal::PoolImpl
{
public:
    s32 create(s32 buffer, u32 size, u32 objectSize); // 0022AE70
    void destroy(s32 buffer, u32 size); // 0022AE2C
    void* alloc(); // 0022918C
    void free(void* object); // 002291A8

    nw::snd::internal::PoolImpl* mNext; // 0
};
