#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class ControllerAddon; }

// 0x4 bytes, as far as is known
class sead::ControllerAddon
{
public:
    SEAD_RTTI_BASE(sead::ControllerAddon);
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

};
