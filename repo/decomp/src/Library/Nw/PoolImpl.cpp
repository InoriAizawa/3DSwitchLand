#include "Library/Nw/InternalPoolImpl.hpp"
#include "Types.hpp"

void nw::snd::internal::PoolImpl::destroy(s32 buffer, u32 size)
{
    nw::snd::internal::PoolImpl* self = this;
    nw::snd::internal::PoolImpl* next = self->mNext;
    while (next) {
        if ((u32)buffer > (u32)(s32)next || (u32)(s32)next >= (u32)(size + buffer)) {
            self = next;
        } else {
            self->mNext = next->mNext;
        }
        next = next->mNext;
    }
}
