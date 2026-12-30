#pragma once

#include "Library/Sound/SoundPosition.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition2D; }

// For sounds without a place, such as those of layouts.
// 0x4 bytes
class al::SoundPosition2D : public al::SoundPosition
{
public:
    SEAD_RTTI_OVERRIDE(al::SoundPosition2D, al::SoundPosition);
    SoundPosition2D(); // 001DCB5C
    virtual void update() {} // never called: not in the game, v0C

};
