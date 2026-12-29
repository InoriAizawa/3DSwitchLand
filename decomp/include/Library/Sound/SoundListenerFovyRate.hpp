#pragma once

#include "Types.hpp"

namespace al { class SoundListenerFovyRate; }

// 0x8 bytes, as far as is known
class al::SoundListenerFovyRate
{
public:
    f32 mFovyDegree; // 0
    f32 mDistanceRate; // 4
};
