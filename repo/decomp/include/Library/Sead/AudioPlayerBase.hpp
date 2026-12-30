#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class AudioPlayerBase; }

// 0x4 bytes, as far as is known
class sead::AudioPlayerBase
{
public:
    SEAD_RTTI_BASE(sead::AudioPlayerBase);
    virtual void initialize() {} // never called: not in the game, v04

};
