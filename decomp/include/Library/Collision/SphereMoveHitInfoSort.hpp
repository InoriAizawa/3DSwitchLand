#pragma once

#include "Types.hpp"

namespace al { class AreaLightId; }
namespace al { class MapLightObject; }
namespace al { class SphereMoveHitInfo; }

// 0x8 bytes, as far as is known
class al::AreaLightId
{
public:
    AreaLightId(); // 0039E168

    s32 mLightId; // 0
    const char* mLightName; // 4
};

// 0x8 bytes, as far as is known
class al::MapLightObject
{
public:
    MapLightObject(); // 0039E158

    const char* mObjectName; // 0
    const char* mLightName; // 4
};

namespace al { void insertionSortSphereMoveHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, void* isLess); } // 0039E178
