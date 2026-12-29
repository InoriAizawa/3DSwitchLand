#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

namespace al { class MapSoundCode; }
namespace al { class MapSoundCodeItem; }

// The variants of a user's sounds for one kind of ground.
// 0x10 bytes, as far as is known
class al::MapSoundCode
{
public:
    bool tryConvertSeId(s32* seId); // 00250084

    const char* mName; // 0
    sead::PtrArray<al::MapSoundCodeItem> mItems; // 4
};
