#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class SeVolumePreset
{
public:
    const char* mName; // 0
    f32* mVolumes; // 4
};
