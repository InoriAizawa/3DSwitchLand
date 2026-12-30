#pragma once

#include "Library/Nw/LinkListNode.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class DisposeCallback; } } } }

// Told before memory with sound data is given back, so that nothing goes on playing from it.
// 0xc bytes, as far as is known
class nw::snd::internal::driver::DisposeCallback
{
public:
    virtual void sf00_40() {} // v00
    virtual void sf04_40() {} // v04
    virtual void invalidateData(void* start, void* end) = 0; // v08

    nw::ut::internal::LinkListNode mDisposeLink; // 4
};
