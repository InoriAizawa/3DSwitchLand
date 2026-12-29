#pragma once

#include "Library/Fog/FogParam.hpp"
#include "Types.hpp"

namespace al { class FogAreaParam; }

// 0x24 bytes, as far as is known
class al::FogAreaParam
{
public:
    FogAreaParam(); // 001BD548

    s32 mAreaId; // 0
    al::FogParam mParam; // 4
};
