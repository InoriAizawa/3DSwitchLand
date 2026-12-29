#pragma once

#include "Types.hpp"

namespace al { class ByamlIter; }

// 0x10 bytes, as far as is known
class PaneMovementSoundCurve
{
public:
    void load(const al::ByamlIter& iter); // 001BBE04
    f32 calc(f32 value); // 001EC558

    f32 mInMin; // 0
    f32 mInMax; // 4
    f32 mOutMin; // 8
    f32 mOutMax; // C
};
