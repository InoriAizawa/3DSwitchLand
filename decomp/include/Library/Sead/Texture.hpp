#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class Texture; }

// 0x4 bytes, as far as is known
class sead::Texture
{
public:
    SEAD_RTTI_BASE(sead::Texture);
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

};
