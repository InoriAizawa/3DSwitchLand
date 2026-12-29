#pragma once

#include "System/Container.hpp"

namespace sead { class ResetEvent; }

// 0x10 bytes, as far as is known
class sead::ResetEvent
{
public:
    virtual void vf00() {}
    sead::ListImpl mSlots; // 4
};
