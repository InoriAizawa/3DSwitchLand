#pragma once

#include "Types.hpp"

namespace al { class MapSoundCodeItem; }

// 0x8 bytes, as far as is known
class al::MapSoundCodeItem
{
public:
    s32 mBaseSoundId; // 0
    s32 mSoundId; // 4
};
